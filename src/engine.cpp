//
// Created by Aditya Dora [I] on 12/4/26.
//

#include "alain/engine.h"
#include "alain/board.h"

Engine::Engine(std::unique_ptr<Board> board, const PlayerTurn c) {
    _board = std::move(board);
    color = c;

}
