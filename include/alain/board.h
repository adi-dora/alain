//
// Created by Aditya Dora [I] on 12/4/26.
//

#ifndef ALAIN_BOARD_H
#define ALAIN_BOARD_H
#include <bitset>
#include <memory>
#include <vector>

enum class GameState {
    IN_PROGRESS,
    WHITE,
    BLACK,
    DRAW
};

enum class PlayerTurn {
    WHITE,
    BLACK
};

enum class Piece {
    PAWN = 0,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
};

class Board {
public:
    Board();

    [[nodiscard]] std::pair<const std::unique_ptr<std::array<std::unique_ptr<std::array<std::string, 8>>, 8>>&, std::bitset<64>> get_board() const;
    [[nodiscard]] GameState get_game_state() const;
    [[nodiscard]] PlayerTurn get_player_turn() const;
    std::vector<std::string>* get_moves();
    std::vector<std::string>* get_moves(PlayerTurn color);
    void make_move(Piece piece, const std::string& old_pos, const std::string& new_pos);
    void make_move(Piece piece, const std::string& old_pos, const std::string& new_pos, Piece new_piece); // promotion
    std::string display_board();

private:
    void initialize_board64();
    void initialize_board_arr() const;
    static const std::pair<int, int>& parse_pos(const std::string& p);
    static int parse_pos64(const std::string& p);
    bool path_clear(const std::string& old_pos, const std::string& new_pos);

    bool is_move_possible(Piece p, const std::string& old_pos, const std::string& new_pos);
    bool opponent_piece_on_square(int pos64);

    std::unique_ptr<std::array<std::unique_ptr<std::array<std::string, 8>>, 8>> _board;

    std::bitset<64> w_pawns64, b_pawns64;
    std::bitset<64> w_rooks64, b_rooks64;
    std::bitset<64> w_knights64, b_knights64;
    std::bitset<64> w_bishops64, b_bishops64;
    std::bitset<64> w_queens64, b_queens64;
    std::bitset<64> w_kings64, b_kings64;
    std::bitset<64> white_board, black_board, full_board;
    PlayerTurn turn;
    GameState game_state;

};

#endif //ALAIN_BOARD_H
