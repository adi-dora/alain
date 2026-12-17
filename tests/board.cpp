//
// Created by Aditya Dora on 12/8/26.
//

#include <gtest/gtest.h>
#include "alain/board.h"


// check the initial board setup
TEST(BoardTest, CheckInitialBoard) {
    auto b = std::make_unique<Board>();
    auto [arr, bitboard] = b->get_board();
    std::string expected_board;
    for (int i = 0; i < 16; i++) {
        expected_board += '1';
    }
    for (int i = 0; i < 32; i++) {
        expected_board += '0';
    }
    for (int i = 0; i < 16; i++) {
        expected_board += '1';
    }
    EXPECT_EQ(bitboard.to_string(), expected_board);
}

TEST(BoardTest, CheckPositionParser) {
    auto b = std::make_unique<Board>();
    char file = 'a' - 1;
    for (int i = 0; i < 8; i++) {
        file++;
        char rank = '1' - 1;
        for (int j = 0; j < 8; j++) {
            rank++;
            auto board_pos = Board::parse_pos(std::string{file, rank});
            auto actual_pos = std::pair{j, i};
            std::cout << "Pos: " << i << ", " << j << "; String pos: " << file << rank << std::endl;
            EXPECT_EQ(board_pos, actual_pos);
            EXPECT_EQ(j * 8 + i, Board::parse_pos64(std::string{file, rank}));
        }

    }

}