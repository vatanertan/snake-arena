#include "Board.h"
#include <iostream>

Board::Board() : rows(0), cols(0), cells(nullptr) {}

Board::Board(int rows, int cols) : rows(rows), cols(cols), cells(nullptr) {
    if (rows > 0 && cols > 0) {
        cells = new char*[rows];
        for (int r = 0; r < rows; ++r) {
            cells[r] = new char[cols];
            for (int c = 0; c < cols; ++c) {
                cells[r][c] = EMPTY_CELL;
            }
        }
    } else {
        this->rows = 0;
        this->cols = 0;
        cells = nullptr;
    }
}

Board::~Board() {
    if (cells != nullptr) {
        for (int r = 0; r < rows; ++r) {
            delete[] cells[r];
        }
        delete[] cells;
        cells = nullptr;
    }
    rows = 0;
    cols = 0;
}

Board::Board(Board &&other) noexcept
    : rows(other.rows), cols(other.cols), cells(other.cells) {
    other.rows = 0;
    other.cols = 0;
    other.cells = nullptr;
}

Board& Board::operator=(Board &&other) noexcept {
    if (this != &other) {
        if (cells != nullptr) {
            for (int r = 0; r < rows; ++r) {
                delete[] cells[r];
            }
            delete[] cells;
        }
        rows = other.rows;
        cols = other.cols;
        cells = other.cells;

        other.rows = 0;
        other.cols = 0;
        other.cells = nullptr;
    }
    return *this;
}

bool Board::inBounds(int r, int c) const {
    return (r >= 0 && r < rows && c >= 0 && c < cols);
}

char Board::get(int r, int c) const {
    if (inBounds(r, c)) {
        return cells[r][c];
    }
    return EMPTY_CELL;
}

void Board::set(int r, int c, char ch) {
    if (inBounds(r, c)) {
        cells[r][c] = ch;
    }
}

void Board::print() const {
    std::cout << "--- Board " << rows << "x" << cols << " ---\n";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            std::cout << cells[r][c];
        }
        std::cout << "\n";
    }
}