#include "Operands.hpp"
#include <array>
#include <cassert>
// #include <cassert>

#ifndef PROCESSOR_H
#define PROCESSOR_H

class Command;

class Processor {
private:
    std::array<dataT, reg_size> reg;
    //std::array<ptrT, vars_size> vars;
    std::array<dataT, mem_size> mem;
    Command* instructionPtr;
    bool exit_code;

public:

    dataT& write_reg(ptrT ptr) {
        assert(ptr < reg_size);
        return reg[ptr];
    }

    dataT read_reg(ptrT ptr) {
        assert(ptr < reg_size);
        return reg[ptr];
    }

    dataT& write_mem(ptrT ptr) {
        assert(ptr < mem_size);
        return mem[ptr];
    }

    dataT read_mem(ptrT ptr) {
        assert(ptr < mem_size);
        return mem[ptr];
    }

    void run();

    // dataT& operator[] (RegOp& ptr) {
    //     ptrT id = ptr.get();
    //     assert(id < reg_size);
    //     return reg[id];
    // }

    // dataT operator[] (RegOp const& ptr) {
    //     ptrT id = ptr.get();
    //     assert(id < reg_size);
    //     return reg[id];
    // }

    // dataT& operator[] (MemOp& ptr) {
    //     ptrT id = ptr.get();
    //     assert(id < mem_size);
    //     return mem[id];
    // }

    // dataT operator[] (MemOp const& ptr) {
    //     ptrT id = ptr.get();
    //     assert(id < mem_size);
    //     return mem[id];
    // }




};

#endif