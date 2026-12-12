#include "Operands.hpp"
#include "InstructionSequence.hpp"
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
    InstructionSequence& sequence;
    bool exit_code = 0;

    bool is_in_bounds() {
        return sequence.is_in_bounds();
    }

protected:
    friend class RegOp;
    friend class MemOp;

    dataT& get_reg(ptrT id) {
        assert(id < reg_size);
        return reg[id];
    }

    dataT& get_mem(ptrT id) {
        assert(id < mem_size);
        return mem[id];
    }

    

public:
    Processor(InstructionSequence& instructionLine) : sequence(instructionLine) {}

    std::string print() {
        std::ostringstream oss;
        for (const auto& elem : reg) {
            oss << elem << " ";
        }

        return oss.str();
    }

    void run();

    dataT get(const OpT& src) {
        return src._get(*this);
    }

    void write(const OpT& dest, dataT val) {
        dest._write(*this, val);
    }

    void halt() {
        exit_code = 1;
    }

    void jump(std::size_t amount) {
        sequence.jump(amount);
    }

};

#endif