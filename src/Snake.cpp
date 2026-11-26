#include "Snake.h"

Snake::Snake(char id, Direction d)
    : id(id), direction(d), score(0), alive(true), next(nullptr) {}

bool Snake::turn(Direction newDir) {
    if (body.getLength() <= 1) {
        direction = newDir;
        return true;
    }
    Segment *head = body.getHead();
    if (head == nullptr) {
        direction = newDir;
        return true;
    }
    Segment *neck = head->getNext();
    int targetRow = head->getRow() + rowDelta(newDir);
    int targetCol = head->getCol() + colDelta(newDir);
    if (neck != nullptr && neck->getRow() == targetRow && neck->getCol() == targetCol) {
        return false;
    }
    direction = newDir;
    return true;
}

void Snake::reverse() {
    body.reverse();
    if (body.getLength() <= 1) {
        direction = oppositeDirection(direction);
    } else {
        Segment *newHead = body.getHead();
        Segment *newNeck = newHead->getNext();
        int dRow = newHead->getRow() - newNeck->getRow();
        int dCol = newHead->getCol() - newNeck->getCol();
        if (dRow == -1 && dCol == 0) {
            direction = Direction::UP;
        } else if (dRow == 1 && dCol == 0) {
            direction = Direction::DOWN;
        } else if (dRow == 0 && dCol == -1) {
            direction = Direction::LEFT;
        } else if (dRow == 0 && dCol == 1) {
            direction = Direction::RIGHT;
        }
    }
}

void Snake::getNextHeadPosition(int &row, int &col) const {
    Segment *head = body.getHead();
    if (head != nullptr) {
        row = head->getRow() + rowDelta(direction);
        col = head->getCol() + colDelta(direction);
    } else {
        row = 0;
        col = 0;
    }
}