#include "Arena.h"
#include <iostream>
#include <sstream>
#include <cctype>

static char bodyCellFor(char snakeId) {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(snakeId)));
}

static void markBodyAsFood(Board &board, const SnakeBody &body) {
    Segment *segment = body.getHead();
    while (segment != nullptr) {
        board.set(segment->getRow(), segment->getCol(), FOOD_CELL);
        segment = segment->getNext();
    }
}

static void moveHeadTo(Board &board, Snake *snake, int row, int col, bool grows) {
    if (!grows) {
        int tailRow, tailCol;
        snake->getBody().popBack(tailRow, tailCol);
        board.set(tailRow, tailCol, EMPTY_CELL);
    }

    Segment *oldHead = snake->getBody().getHead();
    if (oldHead != nullptr) {
        board.set(oldHead->getRow(), oldHead->getCol(), bodyCellFor(snake->getId()));
    }

    snake->getBody().pushFront(row, col);
    board.set(row, col, snake->getId());
}

Arena::Arena() : firstSnake(nullptr), lastSnake(nullptr), tickCount(0) {}

Arena::~Arena() {
    clearSnakes();
}

void Arena::addSnake(Snake *s) {
    if (s == nullptr) return;
    s->setNext(nullptr);
    if (firstSnake == nullptr) {
        firstSnake = s;
        lastSnake = s;
    } else {
        lastSnake->setNext(s);
        lastSnake = s;
    }
}

Snake* Arena::findSnake(char id) const {
    Snake *curr = firstSnake;
    while (curr != nullptr) {
        if (curr->isAlive() && curr->getId() == id) {
            return curr;
        }
        curr = curr->getNext();
    }
    return nullptr;
}

void Arena::clearSnakes() {
    leaderboard.clear();
    Snake *curr = firstSnake;
    while (curr != nullptr) {
        Snake *toDelete = curr;
        curr = curr->getNext();
        delete toDelete;
    }
    firstSnake = nullptr;
    lastSnake = nullptr;
}

void Arena::removeDeadSnakes() {
    Snake *prev = nullptr;
    Snake *curr = firstSnake;
    while (curr != nullptr) {
        if (!curr->isAlive()) {
            Snake *toDelete = curr;
            if (prev != nullptr) {
                prev->setNext(curr->getNext());
            } else {
                firstSnake = curr->getNext();
            }
            if (curr == lastSnake) {
                lastSnake = prev;
            }
            curr = curr->getNext();
            delete toDelete;
        } else {
            prev = curr;
            curr = curr->getNext();
        }
    }
}

void Arena::killSnake(Snake *s) {
    s->setAlive(false);
    std::cout << "Snake " << s->getId() << " died with length "
              << s->getBody().getLength() << " and score " << s->getScore() << ".\n";

    markBodyAsFood(board, s->getBody());
    leaderboard.remove(s);
}

void Arena::moveSnake(Snake *s) {
    int nextRow, nextCol;
    s->getNextHeadPosition(nextRow, nextCol);

    if (!board.inBounds(nextRow, nextCol) || board.get(nextRow, nextCol) == WALL_CELL) {
        std::cout << "Snake " << s->getId() << " hit a wall at ("
                  << nextRow << "," << nextCol << ").\n";
        killSnake(s);
        return;
    }

    char target = board.get(nextRow, nextCol);
    Segment *tail = s->getBody().getTail();
    bool movesIntoOwnTail = (tail != nullptr
        && tail->getRow() == nextRow && tail->getCol() == nextCol);

    if (target == EMPTY_CELL || movesIntoOwnTail) {
        moveHeadTo(board, s, nextRow, nextCol, false);
        return;
    }

    if (target == FOOD_CELL) {
        moveHeadTo(board, s, nextRow, nextCol, true);
        s->addScore(1);
        leaderboard.reposition(s);
        std::cout << "Snake " << s->getId() << " ate food at ("
                  << nextRow << "," << nextCol << ").\n";
        return;
    }

    if (target == bodyCellFor(s->getId())) {
        std::cout << "Snake " << s->getId() << " bit itself at ("
                  << nextRow << "," << nextCol << ").\n";
        killSnake(s);
        return;
    }

    if (target >= 'a' && target <= 'z') {
        char otherId = (char)std::toupper(target);
        Snake *other = findSnake(otherId);
        if (other != nullptr) {
            SnakeBody cutBody = other->getBody().splitAt(nextRow, nextCol);
            int cutLength = cutBody.getLength();
            markBodyAsFood(board, cutBody);

            std::cout << "Snake " << s->getId() << " bit Snake " << other->getId()
                      << " at (" << nextRow << "," << nextCol << "). Snake "
                      << other->getId() << " lost " << cutLength << " segment(s).\n";

            moveHeadTo(board, s, nextRow, nextCol, true);
            s->addScore(1);
            leaderboard.reposition(s);
            std::cout << "Snake " << s->getId() << " ate food at ("
                      << nextRow << "," << nextCol << ").\n";
        }
        return;
    }

    if (target >= 'A' && target <= 'Z') {
        char otherId = target;
        Snake *other = findSnake(otherId);
        if (other != nullptr) {
            std::cout << "Snake " << s->getId() << " and Snake " << other->getId()
                      << " collided head-on at (" << nextRow << "," << nextCol << ").\n";
            int snakeLength = s->getBody().getLength();
            int otherLength = other->getBody().getLength();

            if (snakeLength > otherLength) {
                killSnake(other);
                moveHeadTo(board, s, nextRow, nextCol, true);
                s->addScore(1);
                leaderboard.reposition(s);
                std::cout << "Snake " << s->getId() << " ate food at ("
                          << nextRow << "," << nextCol << ").\n";
            } else if (snakeLength < otherLength) {
                killSnake(s);
            } else {
                killSnake(s);
                killSnake(other);
            }
        }
        return;
    }
}

void Arena::tick() {
    tickCount++;
    std::cout << "--- Tick " << tickCount << " ---\n";
    Snake *curr = firstSnake;
    while (curr != nullptr) {
        Snake *nextInOrder = curr->getNext();
        if (curr->isAlive()) {
            moveSnake(curr);
        }
        curr = nextInOrder;
    }
    removeDeadSnakes();
}

void Arena::cmdInitBoard(const std::string &args) {
    std::stringstream ss(args);
    int r, c;
    ss >> r >> c;
    clearSnakes();
    board = Board(r, c);
    tickCount = 0;
    std::cout << "Board initialized with " << r << " rows and " << c << " columns.\n";
}

void Arena::cmdWall(const std::string &args) {
    std::stringstream ss(args);
    int r, c;
    ss >> r >> c;
    if (!board.inBounds(r, c) || board.get(r, c) != EMPTY_CELL) {
        std::cout << "Error: Cell (" << r << "," << c << ") is not available.\n";
        return;
    }
    board.set(r, c, WALL_CELL);
    std::cout << "Wall placed at (" << r << "," << c << ").\n";
}

void Arena::cmdFood(const std::string &args) {
    std::stringstream ss(args);
    int r, c;
    ss >> r >> c;
    if (!board.inBounds(r, c) || board.get(r, c) != EMPTY_CELL) {
        std::cout << "Error: Cell (" << r << "," << c << ") is not available.\n";
        return;
    }
    board.set(r, c, FOOD_CELL);
    std::cout << "Food placed at (" << r << "," << c << ").\n";
}

void Arena::cmdSpawn(const std::string &args) {
    std::stringstream ss(args);
    char id;
    int r, c, len;
    std::string dirStr;
    ss >> id >> r >> c >> dirStr >> len;

    if (findSnake(id) != nullptr) {
        std::cout << "Error: Snake " << id << " already exists.\n";
        return;
    }

    Direction dir;
    parseDirection(dirStr, dir);
    Direction opp = oppositeDirection(dir);

    for (int i = 0; i < len; ++i) {
        int cr = r + i * rowDelta(opp);
        int cc = c + i * colDelta(opp);
        if (!board.inBounds(cr, cc) || board.get(cr, cc) != EMPTY_CELL) {
            std::cout << "Error: Cannot spawn Snake " << id << " at (" << r << "," << c << ").\n";
            return;
        }
    }

    Snake *s = new Snake(id, dir);
    for (int i = 0; i < len; ++i) {
        int cr = r + i * rowDelta(opp);
        int cc = c + i * colDelta(opp);
        s->getBody().pushBack(cr, cc);
        if (i == 0) {
            board.set(cr, cc, id);
        } else {
            board.set(cr, cc, (char)std::tolower(id));
        }
    }

    addSnake(s);
    leaderboard.insertSorted(s);
    std::cout << "Snake " << id << " spawned at (" << r << "," << c << ") facing "
              << directionToString(dir) << " with length " << len << ".\n";
}

void Arena::cmdTurn(const std::string &args) {
    std::stringstream ss(args);
    char id;
    std::string dirStr;
    ss >> id >> dirStr;

    Snake *s = findSnake(id);
    if (s == nullptr) {
        std::cout << "Error: Snake " << id << " not found.\n";
        return;
    }

    Direction newDir;
    parseDirection(dirStr, newDir);
    if (!s->turn(newDir)) {
        std::cout << "Error: Snake " << id << " cannot turn back.\n";
        return;
    }

    std::cout << "Snake " << id << " is now facing " << directionToString(newDir) << ".\n";
}

void Arena::cmdReverse(const std::string &args) {
    std::stringstream ss(args);
    char id;
    ss >> id;

    Snake *s = findSnake(id);
    if (s == nullptr) {
        std::cout << "Error: Snake " << id << " not found.\n";
        return;
    }

    if (s->getBody().getLength() > 1) {
        Segment *oldHead = s->getBody().getHead();
        Segment *oldTail = s->getBody().getTail();
        board.set(oldHead->getRow(), oldHead->getCol(), (char)std::tolower(id));
        board.set(oldTail->getRow(), oldTail->getCol(), id);
    }

    s->reverse();
    std::cout << "Snake " << id << " reversed and is now facing "
              << directionToString(s->getDirection()) << ".\n";
}

void Arena::cmdTick(const std::string &args) {
    std::stringstream ss(args);
    int n = 1;
    if (!(ss >> n)) {
        n = 1;
    }
    for (int i = 0; i < n; ++i) {
        tick();
    }
}

void Arena::printSnakes() const {
    std::cout << "--- Snakes ---\n";
    if (firstSnake == nullptr) {
        std::cout << "No snakes in the arena.\n";
        return;
    }
    Snake *curr = firstSnake;
    while (curr != nullptr) {
        std::cout << curr->getId() << " "
                  << directionToString(curr->getDirection()) << " "
                  << "length=" << curr->getBody().getLength() << " "
                  << "score=" << curr->getScore() << ": "
                  << curr->getBody() << "\n";
        curr = curr->getNext();
    }
}

void Arena::processCommand(const std::string &line) {
    std::stringstream ss(line);
    std::string cmd;
    if (!(ss >> cmd)) {
        return;
    }

    std::string args;
    std::getline(ss, args);

    if (cmd == "INIT_BOARD") {
        cmdInitBoard(args);
        return;
    }

    bool knownBoardCommand = cmd == "WALL" || cmd == "FOOD" || cmd == "SPAWN"
        || cmd == "TURN" || cmd == "REVERSE" || cmd == "TICK"
        || cmd == "PRINT_BOARD" || cmd == "PRINT_SNAKES"
        || cmd == "PRINT_LEADERBOARD";
    if (!knownBoardCommand) {
        std::cout << "Error: Unknown command '" << cmd << "'.\n";
        return;
    }
    if (!board.isInitialized()) {
        std::cout << "Error: Board not initialized.\n";
        return;
    }

    if (cmd == "WALL") {
        cmdWall(args);
    } else if (cmd == "FOOD") {
        cmdFood(args);
    } else if (cmd == "SPAWN") {
        cmdSpawn(args);
    } else if (cmd == "TURN") {
        cmdTurn(args);
    } else if (cmd == "REVERSE") {
        cmdReverse(args);
    } else if (cmd == "TICK") {
        cmdTick(args);
    } else if (cmd == "PRINT_BOARD") {
        board.print();
    } else if (cmd == "PRINT_SNAKES") {
        printSnakes();
    } else if (cmd == "PRINT_LEADERBOARD") {
        leaderboard.print();
    }
}