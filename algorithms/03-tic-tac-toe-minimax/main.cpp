#include "./Game.h"

int main() {
  bool playAgain = true;

  while (playAgain) {
    TicTacToeApp app;
    app.execute();
    playAgain = app.wantsRestart();
  }

  return 0;
}
