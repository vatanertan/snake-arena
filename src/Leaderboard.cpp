#include "Leaderboard.h"
#include <iostream>

static bool shouldComeBefore(const Snake *a, const Snake *b) {
    if (a->getScore() != b->getScore()) {
        return a->getScore() > b->getScore();
    }
    return a->getId() < b->getId();
}

Leaderboard::~Leaderboard() {
    clear();
}

void Leaderboard::insertSorted(Snake *s) {
    if (s == nullptr) return;
    RankNode *newNode = new RankNode(s);
    if (head == nullptr || shouldComeBefore(s, head->snake)) {
        newNode->next = head;
        head = newNode;
        size++;
        return;
    }
    RankNode *curr = head;
    while (curr->next != nullptr && !shouldComeBefore(s, curr->next->snake)) {
        curr = curr->next;
    }
    newNode->next = curr->next;
    curr->next = newNode;
    size++;
}

bool Leaderboard::remove(Snake *s) {
    if (head == nullptr || s == nullptr) return false;
    if (head->snake == s) {
        RankNode *toDelete = head;
        head = head->next;
        delete toDelete;
        size--;
        return true;
    }
    RankNode *curr = head;
    while (curr->next != nullptr && curr->next->snake != s) {
        curr = curr->next;
    }
    if (curr->next != nullptr) {
        RankNode *toDelete = curr->next;
        curr->next = toDelete->next;
        delete toDelete;
        size--;
        return true;
    }
    return false;
}

void Leaderboard::reposition(Snake *s) {
    if (remove(s)) {
        insertSorted(s);
    }
}

void Leaderboard::clear() {
    RankNode *curr = head;
    while (curr != nullptr) {
        RankNode *toDelete = curr;
        curr = curr->next;
        delete toDelete;
    }
    head = nullptr;
    size = 0;
}

void Leaderboard::print() const {
    std::cout << "--- Leaderboard ---\n";
    if (head == nullptr) {
        std::cout << "No snakes in the arena.\n";
        return;
    }
    int rank = 1;
    RankNode *curr = head;
    while (curr != nullptr) {
        std::cout << rank << ". " << curr->snake->getId()
                  << " score=" << curr->snake->getScore()
                  << " length=" << curr->snake->getBody().getLength() << "\n";
        rank++;
        curr = curr->next;
    }
}
