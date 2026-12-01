#ifndef PACMAN_HPP
#define PACMAN_HPP

#include "../Platform/Map.hpp"
#include "../Mechanics/Score.hpp"
#include "Dot.hpp"

enum GameState { MENU, PLAYING, PAUSED, WIN, GAMEOVER };

struct Pacman {
    int r, c;
    int dir;
    int nextDir;
    bool mouthOpen;
    bool waitingForDirection = true;

    void resetPosition() {
        waitingForDirection = true;
        r = 11;
        c = 14;
        dir = 3;
        nextDir = 3;
        mouthOpen = true;
    }

    void steer(int newDir, GameState gameState, bool& statusChanged) {
        if (gameState != PLAYING) return;
        nextDir = newDir;
        int nr, nc;
        if (waitingForDirection && isValidMove(DotSystemGridRef(), r, c, newDir, nr, nc)) {
            dir = newDir;
            waitingForDirection = false;
            statusChanged = true;
        }
    }

    // Helper agar tidak duplikasi grid; dipanggil lewat overload di bawah
    static const std::vector<std::string>& DotSystemGridRef() {
        static const std::vector<std::string> empty;
        return empty;
    }

    void steerWithGrid(int newDir, GameState gameState, const DotSystem& dots, bool& statusChanged) {
        if (gameState != PLAYING) return;
        nextDir = newDir;
        int nr, nc;
        if (waitingForDirection && isValidMove(dots.grid, r, c, newDir, nr, nc)) {
            dir = newDir;
            waitingForDirection = false;
            statusChanged = true;
        }
    }

    void move(DotSystem& dots, ScoreBoard& scoreBoard, GameState& gameState, bool& wonThisStep) {
        wonThisStep = false;
        int nr, nc;
        if (isValidMove(dots.grid, r, c, nextDir, nr, nc)) {
            dir = nextDir;
        }

        if (!isValidMove(dots.grid, r, c, dir, nr, nc)) {
            mouthOpen = false;
            return;
        }

        r = nr;
        c = nc;
        mouthOpen = !mouthOpen;

        char cell = dots.grid[nr][nc];
        if (cell == '.' || cell == 'o') {
            dots.grid[nr][nc] = ' ';
            dots.dotsLeft--;
            if (cell == 'o') {
                dots.frightenedTimer = 70;
                scoreBoard.addPoints(50);
            } else {
                scoreBoard.addPoints(10);
            }

            if (dots.dotsLeft == 0) {
                scoreBoard.addPoints(200);
                gameState = WIN;
                wonThisStep = true;
            }
        }
    }

    char getDisplayChar() const {
        if (!mouthOpen) return 'O';
        if (dir == 0) return 'v';
        if (dir == 1) return '^';
        if (dir == 2) return '>';
        return '<';
    }
};

#endif
