#ifndef MAP_HPP
#define MAP_HPP

#include <string>
#include <vector>

const int ROWS = 15;
const int COLS = 30;

const std::vector<std::string> MAP_TEMPLATE = {
    "##############################",
    "#o............##............o#",
    "#.###.###.###.##.###.###.###.#",
    "#............................#",
    "#.###.#.#####.##.#####.#.###.#",
    "#.....#.......##.......#.....#",
    "#####.###.###.##.###.###.#####",
    "......#................#......",
    "#####.#.#####.##.#####.#.#####",
    "#.....#.......##.......#.....#",
    "#.###.###.###.##.###.###.###.#",
    "#............................#",
    "#.###.###.###.##.###.###.###.#",
    "#o............##............o#",
    "##############################"
};

// Arah: 0 = Atas, 1 = Bawah, 2 = Kiri, 3 = Kanan
const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

inline bool isValidMove(const std::vector<std::string>& grid, int r, int c, int dir, int& outR, int& outC) {
    int nr = r + DR[dir];
    int nc = (c + DC[dir] + COLS) % COLS; // Lorong kiri-kanan tembus
    if (nr < 0 || nr >= ROWS || grid[nr][nc] == '#') {
        return false;
    }
    outR = nr;
    outC = nc;
    return true;
}

#endif
