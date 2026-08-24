#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#endif

using namespace std;

#define MAX_LENGTH 1000

const int GAME_WIDTH = 50;
const int GAME_HEIGHT = 20;
const int GAME_LEFT = 5;
const int GAME_TOP = 3;

enum class Direction { UP, DOWN, LEFT, RIGHT, NONE };

Direction getOppositeDirection(Direction dir) {
    switch (dir) {
        case Direction::UP: return Direction::DOWN;
        case Direction::DOWN: return Direction::UP;
        case Direction::LEFT: return Direction::RIGHT;
        case Direction::RIGHT: return Direction::LEFT;
        default: return Direction::NONE;
    }
}

enum MoveResult { DEAD, MOVED, ATE };

struct Point {
    int xCoord, yCoord;
    Point() : xCoord(0), yCoord(0) {}
    Point(int x, int y) : xCoord(x), yCoord(y) {}

    bool operator==(const Point &other) const {
        return xCoord == other.xCoord && yCoord == other.yCoord;
    }

    bool isOutOfBounds(int width, int height, int left, int top) const {
        return xCoord <= left || xCoord >= left + width ||
               yCoord <= top || yCoord >= top + height;
    }
};

void hideCursor() {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);
#else
    cout << "\033[?25l";
#endif
}

void gotoxy(int x, int y) {
#ifdef _WIN32
    COORD coord{(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    printf("\033[%d;%dH", y, x);
    fflush(stdout);
#endif
}

#ifdef _WIN32
bool kbhitWrapper() { return kbhit(); }
int getchWrapper() { return getch(); }
#else
bool kbhitWrapper() {
    termios term;
    tcgetattr(STDIN_FILENO, &term);
    termios term2 = term;
    term2.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &term2);
    int bytesWaiting = 0;
    ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
    return bytesWaiting > 0;
}
int getchWrapper() { return getchar(); }
#endif

class Snake {
    int length;
    Direction direction;

public:
    Point body[MAX_LENGTH];
    Snake(int x, int y) {
        length = 1;
        body[0] = Point(x, y);
        direction = Direction::RIGHT;
    }

    int getLength() const { return length; }
    Direction getDirection() const { return direction; }

    void changeDirection(Direction newDirection) {
        if (newDirection != Direction::NONE && newDirection != getOppositeDirection(direction)) {
            direction = newDirection;
        }
    }

    MoveResult move(Point food, Point &oldTail) {
        oldTail = body[length - 1];
        for (int i = length - 1; i > 0; i--)
            body[i] = body[i - 1];

        switch (direction) {
            case Direction::UP: body[0].yCoord--; break;
            case Direction::DOWN: body[0].yCoord++; break;
            case Direction::RIGHT: body[0].xCoord++; break;
            case Direction::LEFT: body[0].xCoord--; break;
            default: break;
        }

        for (int i = 1; i < length; i++)
            if (body[0] == body[i])
                return DEAD;

        if (body[0] == food) {
            body[length] = oldTail;
            length++;
            return ATE;
        }

        return MOVED;
    }
};

class ScoreManager {
    int score = 0;
    int highScore = 0;
    const string filename = "highscore.txt";

public:
    ScoreManager() { loadHighScore(); }

    int getScore() const { return score; }
    int getHighScore() const { return highScore; }
    void incrementScore() { score++; }

    void loadHighScore() {
        ifstream file(filename);
        if (file.is_open()) file >> highScore;
        file.close();
    }

    void saveHighScore() {
        if (score > highScore) {
            highScore = score;
            ofstream file(filename);
            file << highScore;
            file.close();
        }
    }
};

class Board {
    Snake *snake;
    const char SNAKE_BODY = 'O';
    Point food;
    ScoreManager scoreMgr;
    char fruitChar;
    vector<char> fruits = {'@', '*', '$', '&', '%', '+'};

public:
    Board() {
        snake = new Snake(GAME_LEFT + GAME_WIDTH / 2, GAME_TOP + GAME_HEIGHT / 2);
        hideCursor();
        drawBorder();
        spawnFood(); 
    }

    ~Board() { delete snake; }

    void drawBorder() {
        system("clear");
#ifdef _WIN32
        system("cls");
#endif
        for (int x = GAME_LEFT; x <= GAME_LEFT + GAME_WIDTH; x++) {
            gotoxy(x, GAME_TOP); cout << "#";
            gotoxy(x, GAME_TOP + GAME_HEIGHT); cout << "#";
        }
        for (int y = GAME_TOP; y <= GAME_TOP + GAME_HEIGHT; y++) {
            gotoxy(GAME_LEFT, y); cout << "#";
            gotoxy(GAME_LEFT + GAME_WIDTH, y); cout << "#";
        }
        displayCurrentScore();
    }

    void spawnFood() {
        while (true) {
            int x = GAME_LEFT + 1 + rand() % (GAME_WIDTH - 2);
            int y = GAME_TOP + 1 + rand() % (GAME_HEIGHT - 2);
            Point candidate(x, y);
            bool onSnake = false;

            for (int i = 0; i < snake->getLength(); i++) {
                if (candidate == snake->body[i]) {
                    onSnake = true;
                    break;
                }
            }

            if (!onSnake) {
                food = candidate;
                fruitChar = fruits[rand() % fruits.size()];
                gotoxy(food.xCoord, food.yCoord);
                cout << fruitChar;
                break;
            }
        }
    }

    void displayCurrentScore() {
        gotoxy(GAME_LEFT, GAME_TOP - 1);
        cout << "Score: " << scoreMgr.getScore() << "   High Score: " << scoreMgr.getHighScore() << "   ";
    }

    void drawInitialSnake() {
        for (int i = 0; i < snake->getLength(); i++) {
            gotoxy(snake->body[i].xCoord, snake->body[i].yCoord);
            cout << SNAKE_BODY;
        }
        displayCurrentScore();
    }

    bool update() {
        Point oldTail;
        MoveResult r = snake->move(food, oldTail);
        Point head = snake->body[0];

        if (head.isOutOfBounds(GAME_WIDTH, GAME_HEIGHT, GAME_LEFT, GAME_TOP))
            return false;

        if (r == DEAD)
            return false;

        if (r == MOVED) {
            gotoxy(oldTail.xCoord, oldTail.yCoord);
            cout << ' ';
        } else if (r == ATE) {
            scoreMgr.incrementScore();
            displayCurrentScore();
            spawnFood();
        }

        gotoxy(head.xCoord, head.yCoord);
        cout << SNAKE_BODY;

        return true;
    }

    void getInput() {
        if (kbhitWrapper()) {
            int key = getchWrapper();
            if (key == 'w' || key == 'W') snake->changeDirection(Direction::UP);
            else if (key == 'a' || key == 'A') snake->changeDirection(Direction::LEFT);
            else if (key == 's' || key == 'S') snake->changeDirection(Direction::DOWN);
            else if (key == 'd' || key == 'D') snake->changeDirection(Direction::RIGHT);
        }
    }

    void endGameScreen() {
        scoreMgr.saveHighScore();
        system("clear");
#ifdef _WIN32
        system("cls");
#endif
        cout << "\n===== GAME OVER =====\n";
        cout << "Final Score: " << scoreMgr.getScore() << "\n";
        cout << "High Score: " << scoreMgr.getHighScore() << "\n";
        cout << "\n1. Play Again\n2. Exit\n";
        cout << "\nEnter choice: ";
    }
};

int main() {
    srand(time(0));
    const int UPDATE_INTERVAL = 200;

    while (true) {
        Board *board = new Board();
        board->drawInitialSnake();

        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

        while (board->update()) {
            board->getInput();

            std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
            auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

#ifdef _WIN32
            if (elapsedMs < UPDATE_INTERVAL) Sleep(UPDATE_INTERVAL - elapsedMs);
#else
            if (elapsedMs < UPDATE_INTERVAL) usleep((UPDATE_INTERVAL - elapsedMs) * 1000);
#endif

            start = std::chrono::steady_clock::now();
        }

        board->endGameScreen();
        int choice;
        std::cin >> choice;
        if (choice != 1) {
            delete board;
            break;
        }
        delete board;
    }

#ifdef _WIN32
    system("pause");
#else
    std::cout << "\033[?25h";
#endif

    return 0;
}
