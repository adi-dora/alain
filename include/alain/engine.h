//
// Created by Aditya Dora [I] on 12/4/26.
//

#ifndef ALAIN_ENGINE_H
#define ALAIN_ENGINE_H
#include <string>
#include "board.h"

class Engine {
public:
    Engine(Board* board);
    ~Engine();
    Engine(const Engine& other);
    std::string get_move();

private:
    Board* _board;

};

#endif //ALAIN_ENGINE_H
