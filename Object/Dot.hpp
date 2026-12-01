#ifndef DOT_HPP
#define DOT_HPP

#include <string>
#include <vector>
#include "../Platform/Map.hpp"

struct DotSystem {
    std::vector<std::string> grid;
    int dotsLeft = 0;
    int frightenedTimer = 0;

    void resetMap() {
        grid = MAP_TEMPLATE;
        dotsLeft = 0;
        frightenedTimer = 0;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (grid[r][c] == '.' || grid[r][c] == 'o') {
                    dotsLeft++;
                }
            }
        }
    }

    void tickFrightened() {
        if (frightenedTimer > 0) {
            frightenedTimer--;
        }
    }
};

#endif
