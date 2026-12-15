//
// Created by Aditya Dora [I] on 12/4/26.
//

#include "alain/board.h"
#include <memory>


constexpr std::string_view BACKRANK_INITIAL = "RNBQKBNR";
constexpr std::string_view PAWNRANK_INITIAL = "PPPPPPPP";

Board::Board() {
    turn = PlayerTurn::WHITE;
    game_state = GameState::IN_PROGRESS;
    _board = std::make_unique<std::array<std::unique_ptr<std::array<std::string, 8>>, 8>>();
    full_board = 0;
    white_board = 0;
    black_board = 0;
    initialize_board64();
    initialize_board_arr();

}

void Board::initialize_board64() {
    //TODO: assess validity of keeping full_board or querying black_board and white_board
    w_pawns64 = static_cast<unsigned long long>(0b11111111) << 48;
    full_board |= w_pawns64;
    white_board |= w_pawns64;

    b_pawns64 = 0b11111111 << 8;
    full_board |= b_pawns64;
    black_board |= b_pawns64;

    w_rooks64 = static_cast<unsigned long long>(0b10000001) << 56;
    full_board |= w_rooks64;
    white_board |= w_rooks64;

    b_rooks64 = 0b10000001;
    full_board |= b_rooks64;
    black_board |= b_rooks64;

    w_knights64 = static_cast<unsigned long long>(0b01000010) << 56;
    full_board |= w_knights64;
    white_board |= w_knights64;

    b_knights64 = 0b01000010;
    full_board |= b_knights64;
    black_board |= b_knights64;

    w_bishops64 = static_cast<unsigned long long>(0b00100100) << 56;
    full_board |= w_bishops64;
    white_board |= w_bishops64;

    b_bishops64 = 0b00100100;
    full_board |= b_bishops64;
    black_board = w_bishops64;

    w_queens64 = static_cast<unsigned long long>(0b00010000) << 56;
    full_board |= w_queens64;
    white_board |= w_queens64;

    b_queens64 = 0b00010000;
    full_board |= b_queens64;
    black_board |= b_queens64;

    w_kings64 = static_cast<unsigned long long>(0b00001000) << 56;
    full_board |= w_kings64;
    white_board |= w_kings64;

    b_kings64 = 0b00001000;
    full_board |= b_kings64;
    black_board |= b_kings64;
}

void Board::initialize_board_arr() const {
    //TODO: assess validity and need for array-based board
    auto w_back_rank = std::unique_ptr<std::array<std::string, 8>>();
    auto b_back_rank = std::unique_ptr<std::array<std::string, 8>>();
    auto w_pawn_rank = std::unique_ptr<std::array<std::string, 8>>();
    auto b_pawn_rank = std::unique_ptr<std::array<std::string, 8>>();
    for (int i = 0; i < BACKRANK_INITIAL.size(); i++) {
        w_back_rank->at(i) = "W";
        w_back_rank->at(i) += BACKRANK_INITIAL[i];

        b_back_rank->at(i) = "B";
        b_back_rank->at(i) += BACKRANK_INITIAL[i];

        w_pawn_rank->at(i) = "W";
        w_pawn_rank->at(i) += PAWNRANK_INITIAL[i];

        b_pawn_rank->at(i) = "B";
        b_pawn_rank->at(i) += PAWNRANK_INITIAL[i];
    }

    for (int i = 2; i < 6; i++) {
        _board->at(i) = std::unique_ptr<std::array<std::string, 8>>();
        _board->at(i)->fill(".");
    }

    _board->at(0) = std::move(w_back_rank);
    _board->at(1) = std::move(w_pawn_rank);
    _board->at(6) = std::move(b_pawn_rank);
    _board->at(7) = std::move(b_back_rank);

}

std::pair<const std::unique_ptr<std::array<std::unique_ptr<std::array<std::string, 8>>, 8>>&, std::bitset<64>> Board::get_board() const {
    return {_board, full_board};
}

GameState Board::get_game_state() const {
    return game_state;
}

PlayerTurn Board::get_player_turn() const {
    return turn;
}

int Board::parse_pos64(const std::string &p) {
    const auto& [rank, file] = parse_pos(p);

    return rank * 8 + file;
}

const std::pair<int, int>& Board::parse_pos(const std::string &p) {
    if (p.size() != 2) {
        throw std::invalid_argument("Invalid format: Position must be in format {file}{rank}");
    }

    int file = p[0] - 'a';
    int rank = p[1] - '1';

    return {rank, file};

}

bool Board::path_clear(const std::string &old_pos, const std::string &new_pos) {
    //TODO: Bounds checking and making sure there is no wraparound (i.e pawn at left edge of board
    //can't capture something on the right side)

    const int old_pos64 = parse_pos64(old_pos);
    auto &[old_rank, old_file] = parse_pos(old_pos);
    const int new_pos64 = parse_pos64(new_pos);
    auto &[new_rank, new_file] = parse_pos(new_pos);
    const int lower_pos = std::min(old_pos64, new_pos64);
    const int higher_pos = std::max(old_pos64, new_pos64);

    if (old_rank == new_rank) { // same row
        for (int i = lower_pos; i < higher_pos + 1; ++i) {
            if (full_board[i] == 1) {
                return false;
            }
        }
        return true;

    } if (old_file == new_file) { // same column
        for (int i = lower_pos; i < higher_pos + 1; i += 8) {
            if (full_board[i] == 1) {
                return false;
            }
        }
        return true;

    } if (std::abs(new_rank - old_rank) == std::abs(new_file - old_file)) { // same diagonal
        for (int i = lower_pos; i < higher_pos + 1; i += 9) {
            if (full_board[i] == 1) {
                return false;
            }
        }
        return true;
    }
    //knight movement
    return full_board[old_pos64] == 0 && full_board[new_pos64] == 0;

}

bool Board::opponent_piece_on_square(int pos64) {
    if (turn == PlayerTurn::WHITE) {
        return black_board[pos64] == 1;
    }
    return white_board[pos64] == 1;
}

bool Board::is_move_possible(const Piece p, const std::string &old_pos, const std::string &new_pos) {
    auto [old_rank, old_file] = parse_pos(old_pos);
    auto [new_rank, new_file] = parse_pos(new_pos);

    int new_pos64 = parse_pos64(new_pos);
    if (new_pos64 < 0 || new_pos64 > 63 || new_rank > 7 || new_file > 7 || new_rank < 0 || new_file < 0) {
        return false;
    }

    if (!path_clear(old_pos, new_pos)) {
        return false;
    }
    switch (p) {
        case Piece::PAWN:
            if (old_file == new_file) { // move pawn up
                if (old_rank == 2) {
                    return new_rank == old_rank + 1 || new_rank == old_rank + 2;
                }
                return new_rank == old_rank + 1;
            }
            // pawn capturing piece
            return new_rank == old_rank + 1 && (new_file == old_file - 1 || new_file == old_file + 1) && opponent_piece_on_square(new_pos64);

        case Piece::KNIGHT:
            if ((std::abs(new_rank - old_rank) == 1 && std::abs(new_file - old_file) == 2) ||
                (std::abs(new_rank - old_rank) == 2 && std::abs(new_file - old_file) == 1)) {

                return path_clear(old_pos, new_pos);
            }
            return false;

        case Piece::BISHOP:
            return path_clear(old_pos, new_pos);


    }


}



void Board::make_move(Piece piece, const std::string& old_pos, const std::string& new_pos) {
    int old_pos64 = parse_pos64(old_pos);
    if (full_board[old_pos64] == 0) {
        throw std::invalid_argument("No piece on old position");
    }
    if (!is_move_possible(piece, old_pos, new_pos)) {
        throw std::invalid_argument("Move not possible");
    }
    switch (piece) {
        case Piece::PAWN:
            break;
        case Piece::KNIGHT:
            break;
        case Piece::BISHOP:
            break;
        case Piece::ROOK:
            break;
        case Piece::QUEEN:
            break;
        case Piece::KING:
            break;
        default:
            throw std::invalid_argument("Piece type doesn't exist");
    }
}

