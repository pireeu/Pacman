#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
#include <conio.h>
#include <windows.h>

#include "Platform/Map.hpp"
#include "Platform/Menu.hpp"
#include "Object/Dot.hpp"
#include "Object/Pacman.hpp"
#include "Object/Ghost.hpp"
#include "Mechanics/Score.hpp"
#include "Mechanics/Collision.hpp"

int main() {
    std::srand(static_cast<unsigned int>(std::time(0)));
    hideCursor();

    DotSystem dots;
    ScoreBoard scoreBoard;
    Pacman pacman;
    std::vector<Ghost> ghosts = createInitialGhosts();
    GameState gameState = MENU;
    std::string statusText = "SIAP";

    pacman.resetPosition();
    dots.resetMap();

    showOverlay("PAC-MAN LABIRIN", "Makan semua titik dan hindari hantu!");

    auto startNewGame = [&]() {
        scoreBoard.resetForNewGame();
        dots.resetMap();
        pacman.resetPosition();
        ghosts = createInitialGhosts();
        gameState = PLAYING;
        statusText = "PILIH ARAH";
        system("cls");
    };

    auto togglePause = [&]() {
        if (gameState == PLAYING) {
            gameState = PAUSED;
            statusText = "JEDA      ";
        } else if (gameState == PAUSED) {
            gameState = PLAYING;
            statusText = pacman.waitingForDirection ? "PILIH ARAH" : "MAIN      ";
        }
    };

    auto handleSteer = [&](int dir) {
        bool changed = false;
        pacman.steerWithGrid(dir, gameState, dots, changed);
        if (changed) {
            statusText = "MAIN      ";
        }
    };

    while (true) {
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                ch = _getch();
                if (ch == 72) handleSteer(0);
                else if (ch == 80) handleSteer(1);
                else if (ch == 75) handleSteer(2);
                else if (ch == 77) handleSteer(3);
            } else {
                ch = std::tolower(ch);
                if (ch == 'q') break;
                if (gameState == MENU || gameState == WIN || gameState == GAMEOVER) {
                    if (ch == 13) {
                        startNewGame();
                        drawGame(dots, pacman, ghosts, scoreBoard, statusText);
                    }
                } else {
                    if (ch == 'w') handleSteer(0);
                    else if (ch == 's') handleSteer(1);
                    else if (ch == 'a') handleSteer(2);
                    else if (ch == 'd') handleSteer(3);
                    else if (ch == 'p' || ch == 27) {
                        togglePause();
                        drawGame(dots, pacman, ghosts, scoreBoard, statusText);
                    }
                }
            }
        }

        if (gameState == PLAYING) {
            if (!pacman.waitingForDirection) {
                bool won = false;
                pacman.move(dots, scoreBoard, gameState, won);
                if (won) {
                    statusText = "MENANG    ";
                }

                if (gameState == PLAYING) {
                    checkGhostCollisions(ghosts, pacman, dots, scoreBoard, gameState, statusText);
                }

                if (gameState == PLAYING && !pacman.waitingForDirection) {
                    moveGhosts(ghosts, dots, pacman);
                    checkGhostCollisions(ghosts, pacman, dots, scoreBoard, gameState, statusText);
                }

                dots.tickFrightened();
            }

            if (gameState == WIN) {
                showOverlay("KAMU MENANG!", "Skor akhir kamu: " + std::to_string(scoreBoard.score));
            } else if (gameState == GAMEOVER) {
                showOverlay("KETANGKEP HANTU!", "Skor akhir kamu: " + std::to_string(scoreBoard.score));
            } else {
                drawGame(dots, pacman, ghosts, scoreBoard, statusText);
            }
        }

        Sleep(145);
    }

    return 0;
}
