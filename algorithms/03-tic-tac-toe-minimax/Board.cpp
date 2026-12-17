#include "./Board.h"

GameGrid::GameGrid(size_t dimension, size_t winLength) {
  mDim = (dimension >= 3) ? dimension : 3;
  if (winLength >= 2 && winLength <= mDim) {
    mWinLen = winLength;
  } else if (winLength < 2) {
    mWinLen = 2;
  } else {
    mWinLen = mDim;
  }

  mCells = new CellState *[mDim];
  for (size_t row = 0; row < mDim; ++row) {
    mCells[row] = new CellState[mDim];
    for (size_t col = 0; col < mDim; ++col) {
      mCells[row][col] = CellState::None;
    }
  }

  winningIndices = new size_t[mWinLen];
}

GameGrid::GameGrid(const GameGrid &src) : mDim(src.mDim), mWinLen(src.mWinLen) {
  mCells = new CellState *[mDim];
  for (size_t row = 0; row < mDim; ++row) {
    mCells[row] = new CellState[mDim];
    for (size_t col = 0; col < mDim; ++col) {
      mCells[row][col] = src.mCells[row][col];
    }
  }

  winningIndices = new size_t[mWinLen];
}

GameGrid::~GameGrid() {
  delete[] winningIndices;

  if (mCells != nullptr) {
    for (size_t row = 0; row < mDim; ++row) {
      delete[] mCells[row];
    }
    delete[] mCells;
  }
}

GameGrid::CellState GameGrid::cellAt(size_t r, size_t c) const {
  return mCells[r][c];
}

void GameGrid::placeSymbol(size_t r, size_t c, CellState symbol) {
  mCells[r][c] = symbol;
}

GameGrid::CellState GameGrid::scanLine(size_t rowStart, size_t colStart,
                                       int8_t dRow, int8_t dCol) {
  size_t streak = 1;
  size_t r = rowStart, c = colStart;
  winningIndices[0] = r * mDim + c;
  CellState tracked = CellState::None;

  while (r < mDim && c < mDim) {
    CellState current = cellAt(r, c);

    if (current == tracked && tracked != CellState::None) {
      winningIndices[streak] = r * mDim + c;
      ++streak;
    } else {
      streak = 1;
      winningIndices[0] = r * mDim + c;
      tracked = current;
    }

    if (streak >= mWinLen) {
      return tracked;
    }

    r += dRow;
    c += dCol;
  }

  return CellState::None;
}

GameGrid::CellState GameGrid::findWinner() {
  CellState result;

  for (size_t i = 0; i < mDim; ++i) {
    result = scanLine(i, 0, 0, 1);
    if (result != CellState::None)
      return result;

    result = scanLine(0, i, 1, 0);
    if (result != CellState::None)
      return result;

    if (i <= mDim - mWinLen) {
      result = scanLine(mDim - 1 - i, 0, -1, 1);
      if (result != CellState::None)
        return result;

      result = scanLine(mDim - 1, i, -1, 1);
      if (result != CellState::None)
        return result;

      // Main diagonal going down-right
      result = scanLine(0, i, 1, 1);
      if (result != CellState::None)
        return result;

      result = scanLine(i, 0, 1, 1);
      if (result != CellState::None)
        return result;
    }
  }

  return CellState::None;
}

size_t GameGrid::availableCells() const {
  size_t total = 0;
  for (size_t r = 0; r < mDim; ++r) {
    for (size_t c = 0; c < mDim; ++c) {
      if (mCells[r][c] == CellState::None) {
        ++total;
      }
    }
  }
  return total;
}