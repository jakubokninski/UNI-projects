#pragma once
#include <cstddef>
#include <cstdint>

class GameGrid {
public:
  enum class CellState : uint8_t { None = 0, Cross, Circle, TotalStates };

  GameGrid(size_t dimension, size_t winLength);
  GameGrid(const GameGrid &src);
  ~GameGrid();

  CellState cellAt(size_t r, size_t c) const;
  void placeSymbol(size_t r, size_t c, CellState symbol);
  CellState findWinner();
  size_t availableCells() const;

  size_t *winningIndices;

private:
  size_t mDim;
  size_t mWinLen;
  CellState **mCells;

  CellState scanLine(size_t rowStart, size_t colStart, int8_t dRow,
                     int8_t dCol);
};