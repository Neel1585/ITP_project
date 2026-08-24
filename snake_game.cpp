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
    Snake(int x, int y, Direction initDir = Direction::RIGHT) {
        length = 1;
        body[0] = Point(x, y);
        direction = initDir;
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

    bool isOccupying(const Point &pt) const {
        for (int i = 0; i < length; i++) {
            if (body[i] == pt) return true;
        }
        return false;
    }
};

class ScoreManager {
    int score1 = 0;
    int score2 = 0;
    int highScore = 0;
    const string filename = "highscore.txt";

public:
    ScoreManager() { loadHighScore(); }

    int getScore1() const { return score1; }
    int getScore2() const { return score2; }
    int getHighScore() const { return highScore; }
    void incrementScore1() { score1++; }
    void incrementScore2() { score2++; }

    void loadHighScore() {
        ifstream file(filename);
        if (file.is_open()) file >> highScore;
        file.close();
    }

    void saveHighScore() {
        int best = max(score1, score2);
        if (best > highScore) {
            highScore = best;
            ofstream file(filename);
            file << highScore;
            file.close();
        }
    }
};

class Board {
    Snake *snake1;
    Snake *snake2;
    const char SNAKE1_BODY = 'O';
    const char SNAKE2_BODY = 'X';
    Point food;
    ScoreManager scoreMgr;
    char fruitChar;
    vector<char> fruits = {'@', '*', '$', '&', '%', '+'};
    int loser = 0;

public:
    Board() {
        snake1 = new Snake(GAME_LEFT + GAME_WIDTH / 4, GAME_TOP + GAME_HEIGHT / 2, Direction::RIGHT);
        snake2 = new Snake(GAME_LEFT + (3 * GAME_WIDTH) / 4, GAME_TOP + GAME_HEIGHT / 2, Direction::LEFT);
        hideCursor();
        drawBorder();
        spawnFood();
    }

    ~Board() {
        delete snake1;
        delete snake2;
    }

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

            if (!snake1->isOccupying(candidate) && !snake2->isOccupying(candidate)) {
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
        cout << "P1 Score: " << scoreMgr.getScore1() << "  P2 Score: " << scoreMgr.getScore2()
             << "  High Score: " << scoreMgr.getHighScore() << "   ";
    }

    void drawInitialSnake() {
        for (int i = 0; i < snake1->getLength(); i++) {
            gotoxy(snake1->body[i].xCoord, snake1->body[i].yCoord); cout << SNAKE1_BODY;
        }
        for (int i = 0; i < snake2->getLength(); i++) {
            gotoxy(snake2->body[i].xCoord, snake2->body[i].yCoord); cout << SNAKE2_BODY;
        }
        displayCurrentScore();
    }

    bool update() {
        Point oldTail1, oldTail2;
        MoveResult r1 = snake1->move(food, oldTail1);
        MoveResult r2 = snake2->move(food, oldTail2);

        Point head1 = snake1->body[0];
        Point head2 = snake2->body[0];

        if (head1.isOutOfBounds(GAME_WIDTH, GAME_HEIGHT, GAME_LEFT, GAME_TOP)) { loser = 1; return false; }
        if (head2.isOutOfBounds(GAME_WIDTH, GAME_HEIGHT, GAME_LEFT, GAME_TOP)) { loser = 2; return false; }

        if (r1 == DEAD && r2 == DEAD) { loser = 0; return false; }
        if (r1 == DEAD) { loser = 1; return false; }
        if (r2 == DEAD) { loser = 2; return false; }

        if (head1 == head2) { loser = 0; return false; }
        if (snake2->isOccupying(head1)) { loser = 1; return false; }
        if (snake1->isOccupying(head2)) { loser = 2; return false; }

        if (r1 == MOVED) { gotoxy(oldTail1.xCoord, oldTail1.yCoord); cout << ' '; }
        else if (r1 == ATE) { scoreMgr.incrementScore1(); displayCurrentScore(); spawnFood(); }

        if (r2 == MOVED) { gotoxy(oldTail2.xCoord, oldTail2.yCoord); cout << ' '; }
        else if (r2 == ATE) { scoreMgr.incrementScore2(); displayCurrentScore(); spawnFood(); }

        gotoxy(head1.xCoord, head1.yCoord); cout << SNAKE1_BODY;
        gotoxy(head2.xCoord, head2.yCoord); cout << SNAKE2_BODY;

        return true;
    }

    void getInput() {
        if (kbhitWrapper()) {
            int key = getchWrapper();
            if (key == 'w' || key == 'W') snake1->changeDirection(Direction::UP);
            else if (key == 'a' || key == 'A') snake1->changeDirection(Direction::LEFT);
            else if (key == 's' || key == 'S') snake1->changeDirection(Direction::DOWN);
            else if (key == 'd' || key == 'D') snake1->changeDirection(Direction::RIGHT);
            else if (key == 'i' || key == 'I') snake2->changeDirection(Direction::UP);
            else if (key == 'j' || key == 'J') snake2->changeDirection(Direction::LEFT);
            else if (key == 'k' || key == 'K') snake2->changeDirection(Direction::DOWN);
            else if (key == 'l' || key == 'L') snake2->changeDirection(Direction::RIGHT);
        }
    }

    void endGameScreen() {
        scoreMgr.saveHighScore();
        system("clear");
#ifdef _WIN32
        system("cls");
#endif
        cout << "\n===== GAME OVER =====\n";
        if (loser == 1) cout << "Player 2 Wins! (P1 Collided)\n";
        else if (loser == 2) cout << "Player 1 Wins! (P2 Collided)\n";
        else cout << "It's a Tie! (Both Collided)\n";

        cout << "P1 Score: " << scoreMgr.getScore1() << "\n";
        cout << "P2 Score: " << scoreMgr.getScore2() << "\n";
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
