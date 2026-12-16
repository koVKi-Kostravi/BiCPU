#include "Operands.hpp"
#include <cstddef>
#include <vector>
#include <memory>

#ifndef INSTRUCTIONSEQUENCE_H
#define INSTRUCTIONSEQUENCE_H

class Command;

class InstructionSequence {
private:
    std::vector<std::unique_ptr<Command>> sequence;
    std::vector<std::unique_ptr<ConstOp>> created_constants;
    std::size_t position = 0;

    ConstOp& create_const(dataT data) {
        std::unique_ptr<ConstOp> cnst = std::make_unique<ConstOp>(data);
        created_constants.push_back(std::move(cnst));
        
        return *created_constants.back();
    }

protected:
    friend class Processor;

    bool is_in_bounds() const {
        return position < sequence.size();
    }

public:
    Command& get_current() const {
        return *sequence.at(position);
    }

    InstructionSequence& mov(const OpT& dest, const OpT& src);
    InstructionSequence& mov(const OpT& dest, dataT data);

    InstructionSequence& add(const RegOp& dest, const RegOp& addend);
    InstructionSequence& add(const RegOp& dest, dataT data);

    InstructionSequence& hlt();

    void jump(std::size_t amount) {
        position += amount;
    }
};

#endif 