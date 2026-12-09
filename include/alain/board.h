//
// Created by Aditya Dora [I] on 12/4/26.
//

#ifndef ALAIN_BOARD_H
#define ALAIN_BOARD_H
#include <bitset>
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

class Board {
public:
    Board();
    ~Board();
    Board(const Board& other);
    Board& operator=(const Board& other);

    std::pair<std::vector<std::string>*, std::bitset<64>> get_board() const;
    GameState get_game_state();
    PlayerTurn get_player_turn();
    std::vector<std::string>* get_moves();
    void make_move(std::string piece, std::string pos);
    std::string display_board();

private:
    void initialize_board64();

    std::vector<std::string>* _board;
    
    std::bitset<64> w_pawns64, b_pawns64;
    std::bitset<64> w_rooks64, b_rooks64;
    std::bitset<64> w_knights64, b_knights64;
    std::bitset<64> w_bishops64, b_bishops64;
    std::bitset<64> w_queens64, b_queens64;
    std::bitset<64> w_kings64, b_kings64;
    std::bitset<64> full_board;

    PlayerTurn turn;
    GameState game_state;

};

#endif //ALAIN_BOARD_H
