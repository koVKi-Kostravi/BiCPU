#include "Operands.hpp"
#include <cstddef>
#include <vector>
#include <memory>

#ifndef PROGRAMBUILDER_H
#define PROGRAMBUILDER_H

class Command;

//Builds the array of Command (the program for Processor), also owns the constants
class ProgramBuilder {
private:
    friend class Processor;
    std::vector<std::unique_ptr<Command>> sequence;
    std::vector<std::unique_ptr<ConstOp>> created_constants;

    ConstOp& create_const(dataT data) {
        std::unique_ptr<ConstOp> cnst = std::make_unique<ConstOp>(data);
        created_constants.push_back(std::move(cnst));
        
        return *created_constants.back();
    }

public:
    ProgramBuilder& mov(const OpT& dest, const OpT& src);
    ProgramBuilder& mov(const OpT& dest, dataT data);

    ProgramBuilder& add(const RegOp& dest, const RegOp& addend);
    ProgramBuilder& add(const RegOp& dest, dataT data);

    ProgramBuilder& jmp(const OpT& condition, std::ptrdiff_t amount);
    ProgramBuilder& jmp(bool condition, std::ptrdiff_t amount);

    ProgramBuilder& hlt();

    ProgramBuilder& cmt(std::string str);
};

#endif 