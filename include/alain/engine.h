//
// Created by Aditya Dora [I] on 12/4/26.
//

#ifndef ALAIN_ENGINE_H
#define ALAIN_ENGINE_H
#include <memory>
#include <string>

class Board;


class Engine {
public:
    explicit Engine(std::unique_ptr<Board> board);
    std::string get_move();

private:
    std::unique_ptr<Board> _board;

};

#endif //ALAIN_ENGINE_H
