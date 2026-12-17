#include "ProgramBuilder.hpp"
#include "Command.hpp"
#include <cstddef>
#include <memory>


ProgramBuilder& ProgramBuilder::mov(const OpT& dest, const OpT& src) {
    std::unique_ptr<Command> move = std::make_unique<class mov>(dest, src);
    sequence.push_back(std::move(move));

    return *this;
}

ProgramBuilder& ProgramBuilder::mov(const OpT& dest, dataT data) {
    ConstOp& cnst = create_const(data);
    return mov(dest, cnst);
}

ProgramBuilder& ProgramBuilder::add(const RegOp& dest, const RegOp& addend) {
    std::unique_ptr<Command> add = std::make_unique<class add>(dest, addend);
    sequence.push_back(std::move(add));

    return *this;
}

ProgramBuilder& ProgramBuilder::add(const RegOp& dest, dataT data) {
    ConstOp& addend = create_const(data);
    std::unique_ptr<Command> add = std::make_unique<class add>(dest, addend);
    sequence.push_back(std::move(add));

    return *this;
}

ProgramBuilder& ProgramBuilder::jmp(const OpT& condition, std::ptrdiff_t amount) {
    std::unique_ptr<Command> jump = std::make_unique<class jmp>(condition, amount);
    sequence.push_back(std::move(jump));

    return *this;
}

ProgramBuilder& ProgramBuilder::jmp(bool condition, std::ptrdiff_t amount) {
    ConstOp& cnst_boolean = create_const(condition);
    return jmp(cnst_boolean, amount);
}

ProgramBuilder& ProgramBuilder::hlt() {
    std::unique_ptr<Command> halt = std::make_unique<class hlt>();
    sequence.push_back(std::move(halt));

    return *this;
}

ProgramBuilder& ProgramBuilder::cmt(std::string str) {
    std::unique_ptr<Command> comment = std::make_unique<class cmt>(str);
    sequence.push_back(std::move(comment));

    return *this;
}

