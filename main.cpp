#include <iostream>
#include "include/alain/board.h"

int main() {
    // auto b = std::make_unique<Board>();
    Board b = Board();
    std::cout << b.display_board(PlayerTurn::BLACK) << std::endl;
    return 0;

}