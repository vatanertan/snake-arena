#include "SnakeBody.h"
#include <iostream>

SnakeBody::~SnakeBody() {
    clear();
}

SnakeBody::SnakeBody(SnakeBody &&other) noexcept
    : head(other.head), tail(other.tail), length(other.length) {
    other.head = nullptr;
    other.tail = nullptr;
    other.length = 0;
}

SnakeBody& SnakeBody::operator=(SnakeBody &&other) noexcept {
    if (this != &other) {
        clear();
        head = other.head;
        tail = other.tail;
        length = other.length;

        other.head = nullptr;
        other.tail = nullptr;
        other.length = 0;
    }
    return *this;
}

bool SnakeBody::isEmpty() const {
    return length == 0;
}

void SnakeBody::pushFront(int row, int col) {
    Segment *node = new Segment(row, col);
    node->setPrev(nullptr);
    node->setNext(head);
    if (head != nullptr) {
        head->setPrev(node);
    } else {
        tail = node;
    }
    head = node;
    length++;
}

void SnakeBody::pushBack(int row, int col) {
    Segment *node = new Segment(row, col);
    node->setNext(nullptr);
    node->setPrev(tail);
    if (tail != nullptr) {
        tail->setNext(node);
    } else {
        head = node;
    }
    tail = node;
    length++;
}

bool SnakeBody::popBack(int &row, int &col) {
    if (isEmpty()) {
        return false;
    }
    row = tail->getRow();
    col = tail->getCol();
    Segment *toDelete = tail;
    if (head == tail) {
        head = nullptr;
        tail = nullptr;
    } else {
        tail = tail->getPrev();
        tail->setNext(nullptr);
    }
    delete toDelete;
    length--;
    return true;
}

void SnakeBody::reverse() {
    if (head == nullptr || head == tail) {
        return;
    }
    Segment *curr = head;
    while (curr != nullptr) {
        Segment *oldNext = curr->getNext();
        curr->setNext(curr->getPrev());
        curr->setPrev(oldNext);
        curr = oldNext;
    }
    Segment *tmp = head;
    head = tail;
    tail = tmp;
}

Segment* SnakeBody::findAt(int row, int col) const {
    Segment *curr = head;
    while (curr != nullptr) {
        if (curr->getRow() == row && curr->getCol() == col) {
            return curr;
        }
        curr = curr->getNext();
    }
    return nullptr;
}

SnakeBody SnakeBody::splitAt(int row, int col) {
    Segment *target = findAt(row, col);
    if (target == nullptr) {
        return SnakeBody();
    }

    int count = 0;
    for (Segment *p = target; p != nullptr; p = p->getNext()) {
        count++;
    }

    SnakeBody cutPart;
    cutPart.head = target;
    cutPart.tail = this->tail;
    cutPart.length = count;

    if (target == this->head) {
        this->head = nullptr;
        this->tail = nullptr;
        this->length = 0;
    } else {
        Segment *prevSeg = target->getPrev();
        prevSeg->setNext(nullptr);
        this->tail = prevSeg;
        this->length -= count;
    }
    target->setPrev(nullptr);

    return cutPart;
}

void SnakeBody::clear() {
    Segment *curr = head;
    while (curr != nullptr) {
        Segment *toDelete = curr;
        curr = curr->getNext();
        delete toDelete;
    }
    head = nullptr;
    tail = nullptr;
    length = 0;
}

std::ostream& operator<<(std::ostream &os, const SnakeBody &body) {
    Segment *curr = body.getHead();
    bool first = true;
    while (curr != nullptr) {
        if (!first) {
            os << " ";
        }
        os << *curr;
        first = false;
        curr = curr->getNext();
    }
    return os;
}