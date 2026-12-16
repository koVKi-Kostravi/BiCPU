#include "Operands.hpp"
#include <cstddef>
#include <vector>
#include <memory>

#ifndef PROGRAMBUILDER_H
#define PROGRAMBUILDER_H

class Command;

class ProgramBuilder {
private:
    friend class Processor;
    std::vector<std::unique_ptr<Command>> sequence;
    std::vector<std::unique_ptr<ConstOp>> created_constants;
    std::size_t position = 0;

    ConstOp& create_const(dataT data) {
        std::unique_ptr<ConstOp> cnst = std::make_unique<ConstOp>(data);
        created_constants.push_back(std::move(cnst));
        
        return *created_constants.back();
    }
    
    bool is_in_bounds() const {
        return position < sequence.size();
    }

public:
    Command& get_current() const {
        return *sequence.at(position);
    }

    ProgramBuilder& mov(const OpT& dest, const OpT& src);
    ProgramBuilder& mov(const OpT& dest, dataT data);

    ProgramBuilder& add(const RegOp& dest, const RegOp& addend);
    ProgramBuilder& add(const RegOp& dest, dataT data);

    ProgramBuilder& hlt();

    void jump(std::size_t amount) {
        position += amount;
    }
};

#endif 