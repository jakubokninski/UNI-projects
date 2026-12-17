#include "./Game.h"
#include <cctype>

TicTacToeApp::TicTacToeApp()
    : mGrid(nullptr), mActivePlayer(GameGrid::CellState::Cross),
      mFinished(false), mDraw(false), mShouldRestart(false), mGridDimension(3),
      mWinCondition(3), mPlayAgainstComputer(false), mComputerTurn(false),
      mSearchLimit(4) {}

TicTacToeApp::~TicTacToeApp() {
  delete mGrid;
  mGrid = nullptr;
}

void TicTacToeApp::execute() {
  while (true) {
    std::cout << "\n=== MENU GLOWNE ===" << std::endl;
    std::cout << "1. Gra przeciwko AI (zaczyna gracz)" << std::endl;
    std::cout << "2. Gra przeciwko AI (zaczyna AI)" << std::endl;
    std::cout << "3. Gracz vs Gracz" << std::endl;
    std::cout << "4. Wyjscie" << std::endl;
    std::cout << "Wybierz opcje (1-4): ";

    std::string choice;
    if (!std::getline(std::cin, choice)) {
      mShouldRestart = false;
      break;
    }

    if (choice == "4") {
      mShouldRestart = false;
      std::cout << "Do zobaczenia!" << std::endl;
      break;
    }

    if (choice != "1" && choice != "2" && choice != "3") {
      std::cout << "Niepoprawny wybor, sprobuj ponownie." << std::endl;
      continue;
    }

    if (choice == "1") {
      mPlayAgainstComputer = true;
      mComputerTurn = false;
    } else if (choice == "2") {
      mPlayAgainstComputer = true;
      mComputerTurn = true;
    } else {
      mPlayAgainstComputer = false;
      mComputerTurn = false;
    }

    long long sizeInput = 0;
    while (true) {
      std::cout << "Podaj rozmiar planszy (od 3 do 10): ";
      std::string sizeStr;
      if (!std::getline(std::cin, sizeStr))
        break;
      try {
        sizeInput = std::stoll(sizeStr);
        if (sizeInput >= 3 && sizeInput <= 10) {
          mGridDimension = static_cast<size_t>(sizeInput);
          break;
        }
      } catch (...) {
      }
      std::cout << "Niepoprawny rozmiar. Sprobuj ponownie." << std::endl;
    }

    long long streakInput = 0;
    while (true) {
      std::cout << "Podaj wymagana dlugosc linii do zwyciestwa (od 2 do "
                << mGridDimension << "): ";
      std::string streakStr;
      if (!std::getline(std::cin, streakStr))
        break;
      try {
        streakInput = std::stoll(streakStr);
        if (streakInput >= 2 &&
            streakInput <= static_cast<long long>(mGridDimension)) {
          mWinCondition = static_cast<size_t>(streakInput);
          break;
        }
      } catch (...) {
      }
      std::cout << "Niepoprawna dlugosc linii. Sprobuj ponownie." << std::endl;
    }

    runConsoleGame();
  }
}

bool TicTacToeApp::wantsRestart() const { return mShouldRestart; }

void TicTacToeApp::runConsoleGame() {
  delete mGrid;
  mGrid = new GameGrid(mGridDimension, mWinCondition);
  mActivePlayer = GameGrid::CellState::Cross;
  mFinished = false;
  mDraw = false;

  std::cout << "\nRozpoczynanie gry!" << std::endl;
  std::cout << "Wymagany streak: " << mWinCondition << std::endl;

  while (!mFinished) {
    drawBoard();

    if (mPlayAgainstComputer && mComputerTurn) {
      std::cout << "\nRuch komputera..." << std::endl;
      size_t cpuChoice = findOptimalMove(mActivePlayer);
      size_t r = cpuChoice / mGridDimension;
      size_t mc = cpuChoice % mGridDimension;
      mGrid->placeSymbol(r, mc, mActivePlayer);
      std::cout << "AI wykonalo ruch: " << static_cast<char>('A' + mc)
                << (r + 1) << std::endl;

      mComputerTurn = false;

      GameGrid::CellState winner = mGrid->findWinner();
      if (winner != GameGrid::CellState::None) {
        mFinished = true;
      } else if (mGrid->availableCells() == 0) {
        mFinished = true;
        mDraw = true;
      } else {
        mActivePlayer = (mActivePlayer == GameGrid::CellState::Cross)
                            ? GameGrid::CellState::Circle
                            : GameGrid::CellState::Cross;
      }
    } else {
      std::string playerSymbol =
          (mActivePlayer == GameGrid::CellState::Cross) ? "X" : "O";
      std::cout << "\nRuch gracza (" << playerSymbol
                << "). Podaj pole (np. A1): ";
      std::string moveStr;
      if (!std::getline(std::cin, moveStr)) {
        mFinished = true;
        break;
      }

      size_t r = 0, c = 0;
      if (!parseInput(moveStr, r, c)) {
        std::cout << "Niepoprawny format pola lub pole poza plansza (np. A1, "
                     "B4). Sprobuj ponownie."
                  << std::endl;
        continue;
      }

      if (mGrid->cellAt(r, c) != GameGrid::CellState::None) {
        std::cout << "To pole jest juz zajete. Sprobuj ponownie." << std::endl;
        continue;
      }

      mGrid->placeSymbol(r, c, mActivePlayer);

      if (mPlayAgainstComputer) {
        mComputerTurn = true;
      }

      GameGrid::CellState winner = mGrid->findWinner();
      if (winner != GameGrid::CellState::None) {
        mFinished = true;
      } else if (mGrid->availableCells() == 0) {
        mFinished = true;
        mDraw = true;
      } else {
        mActivePlayer = (mActivePlayer == GameGrid::CellState::Cross)
                            ? GameGrid::CellState::Circle
                            : GameGrid::CellState::Cross;
      }
    }
  }

  drawBoard();
  if (mDraw) {
    std::cout << "\nKoniec gry! Remis!" << std::endl;
  } else {
    GameGrid::CellState winner = mGrid->findWinner();
    std::string winnerSymbol =
        (winner == GameGrid::CellState::Cross) ? "X" : "O";
    std::cout << "\nKoniec gry! Zwyciezca: " << winnerSymbol << "!"
              << std::endl;
  }
}

void TicTacToeApp::drawBoard() const {
  if (!mGrid)
    return;

  std::cout << "\n    ";
  for (size_t col = 0; col < mGridDimension; ++col) {
    std::cout << static_cast<char>('A' + col) << "   ";
  }
  std::cout << "\n  +";
  for (size_t col = 0; col < mGridDimension; ++col) {
    std::cout << "---+";
  }
  std::cout << "\n";

  for (size_t row = 0; row < mGridDimension; ++row) {
    if (row + 1 < 10) {
      std::cout << (row + 1) << " |";
    } else {
      std::cout << (row + 1) << "|";
    }

    for (size_t col = 0; col < mGridDimension; ++col) {
      GameGrid::CellState cell = mGrid->cellAt(row, col);
      char symbol = ' ';
      if (cell == GameGrid::CellState::Cross)
        symbol = 'X';
      else if (cell == GameGrid::CellState::Circle)
        symbol = 'O';

      bool partOfWin = false;
      if (mFinished && !mDraw) {
        size_t flatIdx = row * mGridDimension + col;
        for (size_t k = 0; k < mWinCondition; ++k) {
          if (mGrid->winningIndices[k] == flatIdx) {
            partOfWin = true;
            break;
          }
        }
      }

      if (partOfWin) {
        std::cout << "*" << symbol << "*|";
      } else {
        std::cout << " " << symbol << " |";
      }
    }
    std::cout << "\n  +";
    for (size_t col = 0; col < mGridDimension; ++col) {
      std::cout << "---+";
    }
    std::cout << "\n";
  }
}

bool TicTacToeApp::parseInput(const std::string &input, size_t &row,
                              size_t &col) const {
  size_t start = 0;
  while (start < input.size() &&
         std::isspace(static_cast<unsigned char>(input[start]))) {
    start++;
  }
  size_t end = input.size();
  while (end > start &&
         std::isspace(static_cast<unsigned char>(input[end - 1]))) {
    end--;
  }
  std::string trimmed = input.substr(start, end - start);
  if (trimmed.empty())
    return false;

  char colChar = std::toupper(static_cast<unsigned char>(trimmed[0]));
  if (colChar < 'A' || colChar >= 'A' + static_cast<int>(mGridDimension)) {
    return false;
  }
  col = colChar - 'A';

  std::string rowStr = trimmed.substr(1);
  if (rowStr.empty())
    return false;
  for (char c : rowStr) {
    if (!std::isdigit(static_cast<unsigned char>(c))) {
      return false;
    }
  }
  try {
    int rowNum = std::stoi(rowStr);
    if (rowNum < 1 || rowNum > static_cast<int>(mGridDimension)) {
      return false;
    }
    row = rowNum - 1;
    return true;
  } catch (...) {
    return false;
  }
}

// Wybieranie optymalnego ruchu z przycinaniem alfa-beta

size_t TicTacToeApp::findOptimalMove(GameGrid::CellState aiSymbol) {
  int topScore = -500000;
  size_t bestPos = 0;

  std::vector<std::future<std::pair<int, size_t>>> pending;

  for (size_t r = 0; r < mGridDimension; ++r) {
    for (size_t c = 0; c < mGridDimension; ++c) {
      if (mGrid->cellAt(r, c) != GameGrid::CellState::None)
        continue;

      pending.push_back(
          std::async(std::launch::async, [this, r, c, aiSymbol]() {
            GameGrid *simulatedBoard = new GameGrid(*mGrid);
            simulatedBoard->placeSymbol(r, c, aiSymbol);
            int val = alphaBetaSearch(simulatedBoard, 0, false, -500000, 500000,
                                      aiSymbol);
            delete simulatedBoard;
            return std::make_pair(val, r * mGridDimension + c);
          }));
    }
  }

  for (auto &f : pending) {
    auto [val, pos] = f.get();
    if (val > topScore) {
      topScore = val;
      bestPos = pos;
    }
  }

  return bestPos;
}

int TicTacToeApp::alphaBetaSearch(GameGrid *state, size_t depth,
                                  bool isMaximizing, int alpha, int beta,
                                  GameGrid::CellState aiSymbol) {
  GameGrid::CellState opponent = (aiSymbol == GameGrid::CellState::Cross)
                                     ? GameGrid::CellState::Circle
                                     : GameGrid::CellState::Cross;

  GameGrid::CellState result = state->findWinner();
  if (result == aiSymbol)
    return 50000 - static_cast<int>(depth);
  if (result == opponent)
    return static_cast<int>(depth) - 50000;
  if (state->availableCells() == 0)
    return 0;

  if (depth >= mSearchLimit) {
    int h = heuristicScore(state, aiSymbol);
    int cap = 49999 - static_cast<int>(mSearchLimit);
    if (h > cap)
      h = cap;
    if (h < -cap)
      h = -cap;
    return h;
  }

  int best = isMaximizing ? -50000 : 50000;

  for (size_t r = 0; r < mGridDimension; ++r) {
    for (size_t c = 0; c < mGridDimension; ++c) {
      if (state->cellAt(r, c) != GameGrid::CellState::None)
        continue;

      GameGrid *child = new GameGrid(*state);
      child->placeSymbol(r, c, isMaximizing ? aiSymbol : opponent);
      int score = alphaBetaSearch(child, depth + 1, !isMaximizing, alpha, beta,
                                  aiSymbol);
      delete child;

      if (isMaximizing) {
        if (score > best)
          best = score;
        if (score > alpha)
          alpha = score;
      } else {
        if (score < best)
          best = score;
        if (score < beta)
          beta = score;
      }

      if (beta <= alpha)
        return best;
    }
  }

  return best;
}

// Ocena heurystyczna

int TicTacToeApp::heuristicScore(GameGrid *state,
                                 GameGrid::CellState aiSymbol) {
  int total = 0;

  for (size_t i = 0; i < mGridDimension; ++i) {
    total += scoreSingleLine(state, aiSymbol, i, 0, 0, 1);
    total += scoreSingleLine(state, aiSymbol, 0, i, 1, 0);

    if (i <= mGridDimension - mWinCondition) {
      total +=
          scoreSingleLine(state, aiSymbol, mGridDimension - 1 - i, 0, -1, 1);
      total += scoreSingleLine(state, aiSymbol, mGridDimension - 1, i, -1, 1);
      total += scoreSingleLine(state, aiSymbol, 0, i, 1, 1);
      total += scoreSingleLine(state, aiSymbol, i, 0, 1, 1);
    }
  }

  return total;
}

int TicTacToeApp::scoreSingleLine(GameGrid *state, GameGrid::CellState aiSymbol,
                                  size_t r0, size_t c0, int8_t dr, int8_t dc) {
  size_t r = r0, c = c0;
  size_t aiCount = 0, humanCount = 0;

  while (r < mGridDimension && c < mGridDimension) {
    GameGrid::CellState s = state->cellAt(r, c);
    if (s == aiSymbol) {
      ++aiCount;
    } else if (s != GameGrid::CellState::None) {
      ++humanCount;
    }
    r += dr;
    c += dc;
  }

  // Ocena linii
  if (humanCount == 0 && aiCount > 0) {
    if (aiCount >= mWinCondition - 1)
      return 5000;
    if (aiCount == mWinCondition - 2)
      return 250;
    return static_cast<int>(aiCount * 5);
  }
  if (aiCount == 0 && humanCount > 0) {
    if (humanCount >= mWinCondition - 1)
      return -5000;
    if (humanCount == mWinCondition - 2)
      return -250;
    return -static_cast<int>(humanCount * 5);
  }

  // Gdy oba symbole sa na linii
  return 0;
}