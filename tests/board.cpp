//
// Created by Aditya Dora on 12/8/26.
//

#include <gtest/gtest.h>
#include "alain/board.h"


// check the initial board setup
TEST(BoardTest, CheckInitialBoard) {
    auto* b = new Board();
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