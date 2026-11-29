#include "Operands.hpp"
#include <array>
#include <cassert>
#include <stdexcept>
#include <string>
#include <iostream>

#ifndef PROCESSOR_H
#define PROCESSOR_H

class Command;

class Processor {
private:
    std::array<dataT, reg_size> reg = {};
    //std::array<ptrT, vars_size> vars;
    std::array<dataT, mem_size> mem = {};
    Command** instructionPtr;
    bool exit_code = 0;

    dataT& get_ref(RegOp ptr) {
        ptrT id = ptr.get();
        return reg[id]; //will fit, checked during construction of RegOp
    }

    dataT& get_ref(MemOp ptr) {
        ptrT id = ptr.get();
        return mem[id]; //will fit, checked during construction of MemOp
    }

public:

    Processor(Command** instruction_line_start) : instructionPtr(instruction_line_start) {}

    void print() {
        for (const auto& elem : reg) {
            std::cout << elem << " ";
        }
    }

    // dataT& write_reg(ptrT ptr) {
    //     assert(ptr < reg_size);
    //     return reg[ptr];
    // }

    // dataT read_reg(ptrT ptr) {
    //     assert(ptr < reg_size);
    //     return reg[ptr];
    // }

    // dataT& write_mem(ptrT ptr) {
    //     assert(ptr < mem_size);
    //     return mem[ptr];
    // }

    // dataT read_mem(ptrT ptr) {
    //     assert(ptr < mem_size);
    //     return mem[ptr];
    // }

    void run();

    // //TODO: remove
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

    // //TODO: remove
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

    // //TODO: remove
    // dataT operator[] (ConstOp& cnst) { 
    //     return cnst.get_data();
    // }

    // //TODO: remove
    // dataT& operator[] (OpT& operand) {
    //     std::cout << "operator[] from OpT";
    //     return reg[reg_size]; 
    // }

    
    
    dataT get(RegOp ptr) {
        return get_ref(ptr);
    }

    dataT get(MemOp ptr) {
        return get_ref(ptr);
    }

    dataT get(ConstOp ptr) {
        return ptr.get_data();
    }

    dataT get(OpT) {
        std::string msg = "in get(OpT): Operand type is not implemented or OpT";
        throw std::invalid_argument(msg);
    }

    void write(RegOp ptr, dataT val) {
        get_ref(ptr) = val;
    }

    void write(MemOp ptr, dataT val) {
        get_ref(ptr) = val;
    }

    void write(ConstOp, dataT) {
        std::string msg = "Cannot write to a constant";
        throw std::invalid_argument(msg);
    }

    void write(OpT, dataT) {
        std::string msg = "in write(OpT, dataT): Operand type is not implemented or OpT";
        throw std::invalid_argument(msg);
    }

    void halt() {
        exit_code = 1;
    }





};

#endif