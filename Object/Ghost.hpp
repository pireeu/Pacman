#ifndef GHOST_HPP
#define GHOST_HPP

#include <cmath>
#include <cstdlib>
#include <vector>
#include "../Platform/Map.hpp"
#include "Dot.hpp"
#include "Pacman.hpp"

struct Ghost {
    int r, c;
    int dir;
    char symbol;
    int moveCooldown;
};

inline std::vector<Ghost> createInitialGhosts() {
    return {
        {3, 13, 2, 'M', 0},
        {3, 16, 3, 'W', 1},
        {7, 13, 2, 'A', 2},
        {7, 16, 3, 'H', 3}
    };
}

inline void moveGhosts(std::vector<Ghost>& ghosts, const DotSystem& dots, const Pacman& pacman) {
    int opposite[4] = {1, 0, 3, 2};
    bool frightened = dots.frightenedTimer > 0;

    for (auto& ghost : ghosts) {
        ghost.moveCooldown++;
        int interval = frightened ? 3 : 2;
        if (ghost.moveCooldown % interval != 0) continue;

        std::vector<int> valid;
        int nr, nc;
        for (int d = 0; d < 4; d++) {
            if (isValidMove(dots.grid, ghost.r, ghost.c, d, nr, nc)) {
                valid.push_back(d);
            }
        }
        if (valid.empty()) continue;

        std::vector<int> options;
        for (int d : valid) {
            if (d != opposite[ghost.dir]) options.push_back(d);
        }
        if (options.empty()) options = valid;

        int chosen = options[std::rand() % options.size()];
        if ((std::rand() % 100) < 65) {
            double best = frightened ? -1e9 : 1e9;
            for (int d : options) {
                isValidMove(dots.grid, ghost.r, ghost.c, d, nr, nc);
                double dist = std::hypot(nr - pacman.r, nc - pacman.c);
                if (frightened ? (dist > best) : (dist < best)) {
                    best = dist;
                    chosen = d;
                }
            }
        }

        isValidMove(dots.grid, ghost.r, ghost.c, chosen, nr, nc);
        ghost.dir = chosen;
        ghost.r = nr;
        ghost.c = nc;
    }
}

#endif
