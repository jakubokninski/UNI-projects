#pragma once

#include "Board.h"

#include <future>
#include <iostream>
#include <string>
#include <vector>

class TicTacToeApp {
public:
  TicTacToeApp();
  ~TicTacToeApp();

  void execute();
  bool wantsRestart() const;

private:
  GameGrid *mGrid;
  GameGrid::CellState mActivePlayer;
  bool mFinished;
  bool mDraw;
  bool mShouldRestart;

  size_t mGridDimension;
  size_t mWinCondition;

  bool mPlayAgainstComputer;
  bool mComputerTurn;
  size_t mSearchLimit;

  void runConsoleGame();
  void drawBoard() const;
  bool parseInput(const std::string &input, size_t &row, size_t &col) const;

  size_t findOptimalMove(GameGrid::CellState aiSymbol);
  int alphaBetaSearch(GameGrid *state, size_t depth, bool isMaximizing,
                      int alpha, int beta, GameGrid::CellState aiSymbol);
  int heuristicScore(GameGrid *state, GameGrid::CellState aiSymbol);
  int scoreSingleLine(GameGrid *state, GameGrid::CellState aiSymbol, size_t r0,
                      size_t c0, int8_t dr, int8_t dc);
};
