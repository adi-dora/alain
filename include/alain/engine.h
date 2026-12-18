//
// Created by Aditya Dora on 12/4/26.
//

#ifndef ALAIN_ENGINE_H
#define ALAIN_ENGINE_H
#include <memory>
#include <string>

enum class PlayerTurn;
class Board;


class Engine {
public:
    explicit Engine(std::unique_ptr<Board> board, PlayerTurn color);
    std::string get_move();

private:
    std::unique_ptr<Board> _board;
    PlayerTurn color;

};

#endif //ALAIN_ENGINE_H
