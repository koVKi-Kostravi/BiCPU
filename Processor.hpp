#include "Operands.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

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

    std::string print() {
        std::string result = "";
        std::ostringstream oss;
        for (const auto& elem : reg) {
            oss << elem << " ";
        }

        result += oss.str();

        return result;
    }

    void run();

    dataT get(OpT& dest) {
        return dest._get(*this);
    }

    void write(OpT& dest, dataT val) {
        dest._write(*this, val);
    }

    void halt() {
        exit_code = 1;
    }

    dataT& get_reg(ptrT id) {
        assert(id < reg_size);
        return reg[id];
    }

    dataT& get_mem(ptrT id) {
        assert(id < mem_size);
        return mem[id];
    }

};

#endif