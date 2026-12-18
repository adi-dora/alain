//
// Created by Aditya Dora [I] on 12/4/26.
//

#include "alain/board.h"

#include <complex>
#include <memory>


constexpr std::string_view BACKRANK_INITIAL = "RNBQKBNR";
constexpr std::string_view PAWNRANK_INITIAL = "PPPPPPPP";

Board::Board() {
    turn = PlayerTurn::WHITE;
    game_state = GameState::IN_PROGRESS;
    _board = std::make_unique<std::array<std::unique_ptr<std::array<std::string, 8>>, 8>>();
    white_board = 0;
    black_board = 0;
    initialize_board64();
    initialize_board_arr();
    black_castle = white_castle = true;

}

void Board::initialize_board64() {
    w_pawns64 = static_cast<unsigned long long>(0b11111111) << 48;
    white_board |= w_pawns64;

    b_pawns64 = 0b11111111 << 8;
    black_board |= b_pawns64;

    w_rooks64 = static_cast<unsigned long long>(0b10000001) << 56;
    white_board |= w_rooks64;

    b_rooks64 = 0b10000001;
    black_board |= b_rooks64;

    w_knights64 = static_cast<unsigned long long>(0b01000010) << 56;
    white_board |= w_knights64;

    b_knights64 = 0b01000010;
    black_board |= b_knights64;

    w_bishops64 = static_cast<unsigned long long>(0b00100100) << 56;
    white_board |= w_bishops64;

    b_bishops64 = 0b00100100;
    black_board |= b_bishops64;

    w_queens64 = static_cast<unsigned long long>(0b00010000) << 56;
    white_board |= w_queens64;

    b_queens64 = 0b00010000;
    black_board |= b_queens64;

    w_kings64 = static_cast<unsigned long long>(0b00001000) << 56;
    white_board |= w_kings64;

    b_kings64 = 0b00001000;
    black_board |= b_kings64;
}

void Board::initialize_board_arr() const {
    //TODO: assess validity and need for array-based board
    auto w_back_rank = std::make_unique<std::array<std::string, 8>>();
    auto b_back_rank = std::make_unique<std::array<std::string, 8>>();
    auto w_pawn_rank = std::make_unique<std::array<std::string, 8>>();
    auto b_pawn_rank = std::make_unique<std::array<std::string, 8>>();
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
        _board->at(i) = std::make_unique<std::array<std::string, 8>>();
        _board->at(i)->fill(".");
    }

    _board->at(0) = std::move(w_back_rank);
    _board->at(1) = std::move(w_pawn_rank);
    _board->at(6) = std::move(b_pawn_rank);
    _board->at(7) = std::move(b_back_rank);

}

std::pair<const std::unique_ptr<std::array<std::unique_ptr<std::array<std::string, 8>>, 8>>&, std::bitset<64>> Board::get_board() const {
    return {_board, white_board | black_board};
}

GameState Board::get_game_state() const {
    return game_state;
}

PlayerTurn Board::get_player_turn() const {
    return turn;
}

int Board::parse_pos64(const std::string &p) {
    const auto &[rank, file] = parse_pos(p);

    return rank * 8 + file;
}

const std::pair<int, int>& Board::parse_pos(const std::string &p) {
    if (p.size() != 2) {
        throw std::invalid_argument("Invalid format: Position must be in format {file}{rank}");
    }

    int file = p[0] - 'a';
    int rank = p[1] - '1';

    if (file < 0 || file > 7 || rank < 0 || rank > 7) {
        throw std::invalid_argument("Position out of range");
    }

    return {rank, file};

}

bool Board::path_clear(const std::string &old_pos, const std::string &new_pos) {
    //TODO: Bounds checking and making sure there is no wraparound (i.e pawn at left edge of board
    // can't capture something on the right side)

    //TODO: old_pos obviously returns 1, and it should be ok to move to a square if path between is open and opponent
    // piece is on new pos square

    const int old_pos64 = parse_pos64(old_pos);
    auto &[old_rank, old_file] = parse_pos(old_pos);
    const int new_pos64 = parse_pos64(new_pos);
    auto &[new_rank, new_file] = parse_pos(new_pos);
    const int lower_pos = std::min(old_pos64, new_pos64);
    const int higher_pos = std::max(old_pos64, new_pos64);

    if (old_rank == new_rank) { // same row
        for (int i = lower_pos + 1; i < higher_pos; ++i) {
            if (white_board[i] == 1 || black_board[i] == 1) {
                return false;
            }
        }

    } if (old_file == new_file) { // same column
        for (int i = lower_pos + 8; i < higher_pos; i += 8) {
            if (white_board[i] == 1 || black_board[i] == 1) {
                return false;
            }
        }

    }

    if (std::abs(new_rank - old_rank) == std::abs(new_file - old_file)) { // same diagonal
        if ((new_rank > old_rank && new_file > old_file) || (new_rank < old_rank && new_file < old_file)) {
            for (int i = lower_pos + 9; i < higher_pos; i += 9) {
                if (white_board[i] == 1 || black_board[i] == 1) {
                    return false;
                }
            }
        } else {

           for (int i = lower_pos + 7; i < higher_pos; i += 7) {
                if (white_board[i] == 1 || black_board[i] == 1) {
                    return false;
                }
            }
        }
    }

    return (white_board[higher_pos] == 0 && black_board[higher_pos] == 0) || opponent_piece_on_square(higher_pos);

}

bool Board::opponent_piece_on_square(int pos64) {
    if (turn == PlayerTurn::WHITE) {
        return black_board[pos64] == 1;
    }
    return white_board[pos64] == 1;
}


bool Board::piece_on_square(const PlayerTurn &t, const Piece &p, const int pos64) {
    switch (t) {
        case PlayerTurn::WHITE:
            switch (p) {
                case Piece::PAWN:
                    return w_pawns64[pos64];
                case Piece::KNIGHT:
                    return w_knights64[pos64];
                case Piece::BISHOP:
                    return w_bishops64[pos64];
                case Piece::ROOK:
                    return w_rooks64[pos64];
                case Piece::QUEEN:
                    return w_queens64[pos64];
                case Piece::KING:
                    return w_kings64[pos64];
                default:
                    throw std::invalid_argument("unknown piece type for color white");
            }
        case PlayerTurn::BLACK:
            switch (p) {
                case Piece::PAWN:
                    return b_pawns64[pos64];
                case Piece::KNIGHT:
                    return b_knights64[pos64];
                case Piece::BISHOP:
                    return b_bishops64[pos64];
                case Piece::ROOK:
                    return b_rooks64[pos64];
                case Piece::QUEEN:
                    return b_queens64[pos64];
                case Piece::KING:
                    return b_kings64[pos64];
                default:
                    throw std::invalid_argument("unknown piece type for color black");
            }
        default:
            throw std::invalid_argument("unknown color");
    }
}

bool Board::is_move_possible(const Piece& p, const std::string &old_pos, const std::string &new_pos) {
    auto [old_rank, old_file] = parse_pos(old_pos);
    auto [new_rank, new_file] = parse_pos(new_pos);

    const int old_pos64 = parse_pos64(old_pos);
    const int new_pos64 = parse_pos64(new_pos);


    if (!piece_on_square(turn, p, old_pos64)) {
        throw std::logic_error("No piece on current position");
    }

    //TODO: Make sure board bound checking not necessary, since parse_pos should handle it

    if (!path_clear(old_pos, new_pos)) {
        return false;
    }
    switch (p) {
        case Piece::PAWN:
            if (old_file == new_file) { // move pawn up
                //TODO: pawn moving up, which is based on white board, need to move pawn downward for black; also account for path clear
                if (old_rank == 2) {
                    return new_rank == old_rank + 1 || new_rank == old_rank + 2;
                }
                return new_rank == old_rank + 1;
            }
            // pawn capturing piece
            //TODO: Handle en passant
            return new_rank == old_rank + 1 && (new_file == old_file - 1 || new_file == old_file + 1) && opponent_piece_on_square(new_pos64);

        case Piece::KNIGHT:
            if ((std::abs(new_rank - old_rank) == 1 && std::abs(new_file - old_file) == 2) ||
                (std::abs(new_rank - old_rank) == 2 && std::abs(new_file - old_file) == 1)) {

                return path_clear(old_pos, new_pos);
            }
            return false;

        case Piece::BISHOP:
            if (std::abs(new_rank - old_rank) == std::abs(new_file - old_file)) {

                return path_clear(old_pos, new_pos);
            }
            return false;

        case Piece::ROOK:
            if (new_rank == old_rank || new_file == old_file) {
                return path_clear(old_pos, new_pos);
            }
            return false;

        case Piece::QUEEN:
            if (std::abs(new_rank - old_rank) == std::abs(new_file - old_file) || new_rank == old_rank || new_file == old_file) {

                return path_clear(old_pos, new_pos);
            }
            return false;

        case Piece::KING:
            //TODO: need to check for castling and that the king can't go to a square that is being threatened by another peice
            return false;

        default:
            throw std::invalid_argument("invalid piece type");

    }


}



void Board::make_move(Piece piece, const std::string& old_pos, const std::string& new_pos) {
    int old_pos64 = parse_pos64(old_pos);
    if (white_board[old_pos64] == 0 && black_board[old_pos64] == 0) {
        throw std::invalid_argument("No piece on old position");
    }
    if (!is_move_possible(piece, old_pos, new_pos)) {
        throw std::logic_error("Move not possible");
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

std::string Board::display_board(PlayerTurn c) {
    std::string board_str;
    switch (c) {
        case PlayerTurn::WHITE:
            for (int i = 7; i >= 0; i--) {
                board_str += "  —————————————————————————————————\n";
                board_str += std::to_string(i + 1);
                board_str += " | ";
                for (int j = 7; j >= 0; j--) {
                    const auto pos = i*8 + j;
                    if (w_pawns64[pos] == 1) {
                        board_str += "\u2659 | ";
                    } else if (w_knights64[pos] == 1) {
                        board_str += "\u2658 | ";
                    } else if (w_bishops64[pos] == 1) {
                        board_str += "\u2657 | ";
                    } else if (w_rooks64[pos] == 1) {
                        board_str += "\u2656 | ";
                    } else if (w_queens64[pos] == 1) {
                        board_str += "\u2655 | ";
                    } else if (w_kings64[pos] == 1) {
                        board_str += "\u2654 | ";
                    } else if (b_pawns64[pos] == 1) {
                        board_str += "\u265f | ";
                    } else if (b_knights64[pos] == 1) {
                        board_str += "\u265e | ";
                    } else if (b_bishops64[pos] == 1) {
                        board_str += "\u265d | ";
                    } else if (b_rooks64[pos] == 1) {
                        board_str += "\u265c | ";
                    } else if (b_queens64[pos] == 1) {
                        board_str += "\u265b | ";
                    } else if (b_kings64[pos] == 1) {
                        board_str += "\u265a | ";
                    } else {
                        board_str += "  | ";
                    }

                }
                board_str += '\n';
            }
            board_str += "  —————————————————————————————————\n";
            board_str += "   ";
            for (auto k = 'a'; k <= 'h'; k++) {
                board_str += ' ';
                board_str += k;
                board_str += "  ";
            }
            break;
        case PlayerTurn::BLACK:
            for (auto i = 0; i < 8; i++) {
                board_str += "  —————————————————————————————————\n";
                board_str += std::to_string(i + 1);
                board_str += " | ";
                for (auto j = 0; j < 8; j++) {
                    const auto pos = i*8 + j;
                    if (w_pawns64[pos] == 1) {
                        board_str += "\u2659 | ";
                    } else if (w_knights64[pos] == 1) {
                        board_str += "\u2658 | ";
                    } else if (w_bishops64[pos] == 1) {
                        board_str += "\u2657 | ";
                    } else if (w_rooks64[pos] == 1) {
                        board_str += "\u2656 | ";
                    } else if (w_queens64[pos] == 1) {
                        board_str += "\u2655 | ";
                    } else if (w_kings64[pos] == 1) {

                        board_str += "\u2654 | ";
                    } else if (b_pawns64[pos] == 1) {
                        board_str += "\u265f | ";
                    } else if (b_knights64[pos] == 1) {
                        board_str += "\u265e | ";
                    } else if (b_bishops64[pos] == 1) {
                        board_str += "\u265d | ";
                    } else if (b_rooks64[pos] == 1) {
                        board_str += "\u265c | ";
                    } else if (b_queens64[pos] == 1) {
                        board_str += "\u265b | ";
                    } else if (b_kings64[pos] == 1) {
                        board_str += "\u265a | ";
                    } else {
                        board_str += "  | ";
                    }

                }
                board_str += '\n';
            }
            board_str += "  —————————————————————————————————\n";
            board_str += "   ";
            for (auto k = 'h'; k >= 'a'; k--) {
                board_str += ' ';
                board_str += k;
                board_str += "  ";
            }
            break;
        default:
            throw std::invalid_argument("color not recognized");
    }

    return board_str;
}


std::string Board::display_board() {
    return display_board(turn);
}

