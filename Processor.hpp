#include "Operands.hpp"
#include <array>
#include <cassert>
#include <iostream>

#ifndef PROCESSOR_H
#define PROCESSOR_H

class Command;

class Processor {
public: //TODO private:
    std::array<dataT, reg_size> reg = {};
    //std::array<ptrT, vars_size> vars;
    std::array<dataT, mem_size> mem = {};
    Command** instructionPtr;
    bool exit_code = 0;

public:

    Processor(Command** instruction_line_start) : instructionPtr(instruction_line_start) {}

    void print() {
        for (const auto& elem : reg) {
            std::cout << elem << " ";
        }

        std::cout << "\n";
    }

    void run();

    dataT get(OpT& dest) {
        return dest.get(*this);
    }

    void write(OpT& dest, dataT val) {
        dest.write(*this, val);
    }

    void halt() {
        exit_code = 1;
    }





};

#endif