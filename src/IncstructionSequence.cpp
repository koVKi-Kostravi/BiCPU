#include "InstructionSequence.hpp"
#include "Command.hpp"


InstructionSequence& InstructionSequence::mov(const OpT& dest, const OpT& src) {
    std::unique_ptr<Command> move = std::make_unique<class mov>(dest, src);
    sequence.push_back(std::move(move));

    return *this;
}

InstructionSequence& InstructionSequence::mov(const OpT& dest, dataT data) {
    ConstOp& cnst = create_const(data);
    return mov(dest, cnst);
}

InstructionSequence& InstructionSequence::add(const RegOp& dest, const RegOp& addend) {
    std::unique_ptr<Command> add = std::make_unique<class add>(dest, addend);
    sequence.push_back(std::move(add));

    return *this;
}

InstructionSequence& InstructionSequence::add(const RegOp& dest, dataT data) {
    ConstOp& addend = create_const(data);
    std::unique_ptr<Command> add = std::make_unique<class add>(dest, addend);
    sequence.push_back(std::move(add));

    return *this;
}

InstructionSequence& InstructionSequence::hlt() {
    std::unique_ptr<Command> halt = std::make_unique<class hlt>();
    sequence.push_back(std::move(halt));

    return *this;
}

