#include "Operands.hpp"
#include "InstructionLine.hpp"
#include <array>
#include <cassert>
#include <cstddef>
#include <sstream>
#include <string>

#ifndef PROCESSOR_H
#define PROCESSOR_H

class Command;

class Processor {
private: 
    std::array<dataT, reg_size> reg = {};
    //std::array<ptrT, vars_size> vars;
    std::array<dataT, mem_size> mem = {};
    InstructionLine& instrucionLine;
    bool exit_code = 0;

public:
    Processor(InstructionLine& instructionLine) : instrucionLine(instructionLine) {}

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

    dataT get(const OpT& dest) {
        return dest._get(*this);
    }

    void write(const OpT& dest, dataT val) {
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

    void jump(std::size_t amount) {
        instrucionLine.jump(amount);
    }

};

#endif