//
// Created by Aditya Dora [I] on 12/4/26.
//

#include "alain/board.h"

Board::Board() {
    turn = PlayerTurn::WHITE;
    game_state = GameState::IN_PROGRESS;
    _board = new std::vector<std::string>();
    full_board = 0;
    initialize_board64();

}

void Board::initialize_board64() {
    w_pawns64 = static_cast<unsigned long long>(0b11111111) << 48;
    full_board |= w_pawns64;
    b_pawns64 = 0b11111111 << 8;
    full_board |= b_pawns64;
    w_rooks64 = static_cast<unsigned long long>(0b10000001) << 56;
    full_board |= w_rooks64;
    b_rooks64 = 0b10000001;
    full_board |= b_rooks64;
    w_knights64 = static_cast<unsigned long long>(0b01000010) << 56;
    full_board |= w_knights64;
    b_knights64 = 0b01000010;
    full_board |= b_knights64;
    w_bishops64 = static_cast<unsigned long long>(0b00100100) << 56;
    full_board |= w_bishops64;
    b_bishops64 = 0b00100100;
    full_board |= b_bishops64;
    w_queens64 = static_cast<unsigned long long>(0b00010000) << 56;
    full_board |= w_queens64;
    b_queens64 = 0b00010000;
    full_board |= b_queens64;
    w_kings64 = static_cast<unsigned long long>(0b00001000) << 56;
    full_board |= w_kings64;
    b_kings64 = 0b00001000;
    full_board |= b_kings64;
}

std::pair<std::vector<std::string>*, std::bitset<64>> Board::get_board() const {
    return {_board, full_board};
}

