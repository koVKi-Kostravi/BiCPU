#include "Operands.hpp"
#include "ProgramBuilder.hpp"
#include "ProcessorHook.hpp"
#include <array>
#include <cassert>
#include <cstddef>
#include <string>
#include <vector>
#include <memory>

#ifndef PROCESSOR_H
#define PROCESSOR_H

class Command;
class ProcessorHook;

class Processor {
private: 
    std::array<dataT, reg_size> reg_ = {};
    std::array<dataT, mem_size> mem_ = {};

    ProcessorHook log;

    std::vector<std::unique_ptr<Command>> sequence;
    std::size_t position = 0;

    std::vector<std::unique_ptr<ConstOp>> created_constants;

    bool exit_code = 0;
    //bool if_flag = 0;

    //helpers:
    bool is_in_bounds() {
        return position < sequence.size();
    }

    Command& current_command() {
        return *sequence.at(position);
    }

    //used for RegOp and MemOp data management
    friend class RegOp;
    friend class MemOp;

    dataT& get_reg(ptrT id) {
        assert(id < reg_size);
        return reg_[id];
    }

    dataT& get_mem(ptrT id) {
        assert(id < mem_size);
        return mem_[id];
    }  

    //used for mov and add data access
    friend class mov;
    friend class add;


    dataT get(const OpT& src) {
        return src._get(*this);
    }

    void write(const OpT& dest, dataT val) {
        dest._write(*this, val);
    }

    friend class jmp;
    friend class cmt;

    void jump(std::size_t amount) {
        position += amount;
    }

    friend class hlt;

    void halt() {
        exit_code = 1;
    }

    //helpers for hook
    friend class ProcessorHook;

    std::string reg_to_string() {
        std::string str_reg;

        str_reg += "reg[";

        for (const auto& elem : reg_) {
            str_reg += std::to_string(elem) += " ";
        }

        str_reg.pop_back();
        str_reg += "]";

        return str_reg;
    }

    std::string mem_to_string() {
        std::string str_mem;

        str_mem += "mem[";

        for (const auto& elem : mem_) {
            str_mem += std::to_string(elem) += " ";
        }

        str_mem.pop_back();
        str_mem += "]";
        
        return str_mem;
    }

    int ptr_position() {
        return position;
    }

public:
    Processor(ProgramBuilder& built_program);

    void run();

    void print() {
        log.print();
    }
};

#endif