#include <iostream>
#include <vector>
#include <cstdio>

#include <locale>
#include <clocale>
// #include <conio.h>
// #include <windows.h>
// #include <io.h>     
// #include <fcntl.h> 
// #include <thread>
// #include <chrono>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <unistd.h>
    #include <termios.h>
    #include <fcntl.h>
    #include <sys/ioctl.h>
#endif

#include "Snake.h"
#include "GameGrid.h"
#include "Food.h"

using namespace std;

// Cross-platform sleep function (milliseconds)
void sleep_ms(int ms) {
    #ifdef _WIN32
        Sleep(ms);
    #else
        usleep(ms * 1000);
    #endif
}


void showCursor() {
    // HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    // CONSOLE_CURSOR_INFO info;
    // info.dwSize = 100;
    // info.bVisible = TRUE;
    // SetConsoleCursorInfo(consoleHandle, &info);

    #ifdef _WIN32
        HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO info;
        info.dwSize = 100;
        info.bVisible = TRUE;
        SetConsoleCursorInfo(consoleHandle, &info);
    #else
        cout << "\e[?25h" << flush;  // ANSI escape to show cursor
    #endif
}

// Cross-platform kbhit() and getch()
#ifdef _WIN32
    // Use _kbhit() and _getch() directly
    #define kbhit _kbhit
    #define getch _getch
#else
    int kbhit() {
        static const int STDIN = 0;
        static bool initialized = false;

        if (!initialized) {
            termios term;
            tcgetattr(STDIN, &term);
            term.c_lflag &= ~ICANON;  // Disable line buffering
            term.c_lflag &= ~ECHO;    // Turn off echo
            tcsetattr(STDIN, TCSANOW, &term);
            setbuf(stdin, NULL);
            initialized = true;
        }

        int bytesWaiting;
        ioctl(STDIN, FIONREAD, &bytesWaiting);
        return bytesWaiting > 0;
    }

    int getch() {
        return getchar();
    }
#endif

// Cross-platform clear screen
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    // system("clear");
    std::cout << "\033[H\033[2J\033[3J" << std::flush;
#endif
}

// void clearScreen() {
//     system("cls");
// }

// A Player bundles the state that must exist once per snake in the round.
// The number of snakes in a Round is expressed as players.size() below,
// instead of being implied by how many separately-named variables exist.
struct Player {
    Snake snake;
    char direction;
    int score;
};

int main() {
    // system("chcp 65001");
    // Sleep(5000);
    // system("cls");

    clearScreen();

    #ifdef _WIN32
        system("chcp 65001"); // Enable UTF-8 console on Windows
    #else
        setlocale(LC_ALL, "");
        std::locale::global(std::locale(""));
    #endif  
    // Cross-platform clear screen
    
    // clearScreen();
    

    bool playAgain = true;

    while(playAgain){

        GameGrid grid(20, 20);
        Food food(grid.getHeight(), grid.getWidth());

        // The round's snake count lives here, in one place, as the size of
        // this vector. Adding the second player is the only change to this
        // block: one more push_back, nothing else about the loop below.
        vector<Player> players;
        players.push_back(Player{
            Snake(grid.getWidth() * 3 / 4, grid.getHeight() / 2, 2, grid.getHeight(), grid.getWidth()),
            'A', // P1 starts moving left (arrow keys)
            0
        });
        players.push_back(Player{
            Snake(grid.getWidth() / 4, grid.getHeight() / 2, 2, grid.getHeight(), grid.getWidth()),
            'D', // P2 starts moving right (WASD)
            0
        });

        food.randomFoodPosition(players[0].snake.getSnakeBody(), players[1].snake.getSnakeBody());

        bool gameOver = false;
        int loser = 0;

        while (!gameOver) {
            // Draw
            // grid.clearScreen();
            grid.drawGameGrid(players[0].snake, players[1].snake, food, players[0].score, players[1].score);
            
            // Input
            if (kbhit()) {
                char input = getch();
                if (input == 'x' || input == 'X'){
                    break;
                }
                // P2 controls: W A S D
                if (input == 'w' || input == 'W' || input == 'a' || input == 'A' ||
                    input == 's' || input == 'S' || input == 'd' || input == 'D') {
                    players[1].direction = toupper(input);
                }
                // P1 controls: Arrow keys (Windows: 224 then scan code)
                #ifdef _WIN32
                if (input == (char)224) {
                    char arrow = getch();
                    if (arrow == 72) players[0].direction = 'W'; // Up
                    else if (arrow == 80) players[0].direction = 'S'; // Down
                    else if (arrow == 75) players[0].direction = 'A'; // Left
                    else if (arrow == 77) players[0].direction = 'D'; // Right
                }
                #else
                // Linux/Mac: ESC [ A/B/C/D
                if (input == 27) {
                    if (kbhit()) {
                        char seq1 = getch();
                        if (seq1 == '[' && kbhit()) {
                            char seq2 = getch();
                            if (seq2 == 'A') players[0].direction = 'W'; // Up
                            else if (seq2 == 'B') players[0].direction = 'S'; // Down
                            else if (seq2 == 'D') players[0].direction = 'A'; // Left
                            else if (seq2 == 'C') players[0].direction = 'D'; // Right
                        }
                    }
                }
                #endif
            }

            for (auto& player : players) {
                player.snake.move(player.direction, false);
            }

            // Wall/self collision for any player
            for (size_t i = 0; i < players.size() && !gameOver; ++i) {
                if (players[i].snake.isCollision()) {
                    loser = static_cast<int>(i) + 1;
                    gameOver = true;
                }
            }

            // Head-vs-other-snake collision, for any pair
            for (size_t i = 0; i < players.size() && !gameOver; ++i) {
                const Point& head = players[i].snake.getSnakeBody()[0];
                for (size_t j = 0; j < players.size() && !gameOver; ++j) {
                    if (i == j) continue;
                    for (const auto& seg : players[j].snake.getSnakeBody()) {
                        if (head.x == seg.x && head.y == seg.y) {
                            loser = static_cast<int>(i) + 1;
                            gameOver = true;
                            break;
                        }
                    }
                }
            }

            if (gameOver) break;

            // Check food collision
            for (auto& player : players) {
                if (player.snake.getSnakeBody()[0].x == food.getPosition().x &&
                    player.snake.getSnakeBody()[0].y == food.getPosition().y) {
                    player.score += 10;
                    player.snake.move(player.direction, true);
                    food.randomFoodPosition(players[0].snake.getSnakeBody(), players[1].snake.getSnakeBody());
                    break;
                }
            }

           
            // Sleep(200); // Game speed

            sleep_ms(200);
        }
    

        if (playAgain) {  // Only show if not quit with 'X'
            grid.showGameOver(players[0].score, players[1].score, loser);
            
            // Wait for user choice
            bool validInput = false;
            while (!validInput) {
                if (kbhit()) {
                    char choice = getch();
                    
                    if (choice == '\r' || choice == '\n') {  // ENTER key
                        playAgain = true;
                        validInput = true;
                        // system("cls");

                        clearScreen();
                    } else if (choice == 'q' || choice == 'Q') {  // Q key
                        playAgain = false;
                        validInput = true;
                    }
                }
                // Sleep(50);  // Small delay to prevent CPU overuse
                sleep_ms(50);
            }
        }
        // cout << "Game Over! Final score: " << score << "\n";
        // system("pause");
    }

    // system("cls");
    clearScreen();
    
    cout << "\n\n";
    cout << "    ╔══════════════════════════════════════════════════════╗\n";
    cout << "    ║                                                      ║\n";
    cout << "    ║    Thanks for playing Snake Game by SnakeByte++! 🐍  ║\n";
    cout << "    ║                                                      ║\n";
    cout << "    ╚══════════════════════════════════════════════════════╝\n";
    cout << "\n";
    return 0;
}
