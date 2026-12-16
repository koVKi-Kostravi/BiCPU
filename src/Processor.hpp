#include "Operands.hpp"
#include "ProgramBuilder.hpp"
#include "ProcessorHook.hpp"
#include <array>
#include <cassert>
#include <cstddef>
#include <string>

#ifndef PROCESSOR_H
#define PROCESSOR_H

class Command;
class ProcessorHook;

class Processor {
private: 
    std::array<dataT, reg_size> reg = {};
    std::array<dataT, mem_size> mem = {};

    ProcessorHook log;

    std::vector<std::unique_ptr<Command>> sequence;
    std::size_t position = 0;

    bool exit_code = 0;
    bool if_flag = 0;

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
    Processor(ProgramBuilder& built_program);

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
        position += amount;
    }

    void print() {
        log.print();
    }

    std::string reg_to_string() {
        std::string str_reg;

        str_reg += "reg[";

        for (const auto& elem : reg) {
            str_reg += std::to_string(elem) += " ";
        }

        str_reg.pop_back();
        str_reg += "]";

        return str_reg;
    }

    std::string mem_to_string() {
        std::string str_mem;

        str_mem += "mem[";

        for (const auto& elem : mem) {
            str_mem += std::to_string(elem) += " ";
        }

        str_mem.pop_back();
        str_mem += "]";
        
        return str_mem;
    }

private:
    bool is_in_bounds() {
        return position < sequence.size();
    }

    Command& current_command() {
        return *sequence.at(position);
    }

};

#endif