#include "ProgramBuilder.hpp"
#include "Command.hpp"
#include <cstddef>
#include <memory>
#include <iostream>
#include <iterator>

void ProgramBuilder::print() {
    for (std::size_t i = 0; i < sequence.size(); i++) {
        std::cout << i << ": " << sequence[i]->to_string() << "\n";
    }

    std::cout << "\n";
}

void ProgramBuilder::append(ProgramBuilder& other) {
    sequence.insert(
        sequence.end(), 
        std::make_move_iterator(other.sequence.begin()), 
        std::make_move_iterator(other.sequence.end()));


    created_constants.insert(
        created_constants.end(), 
        std::make_move_iterator(other.created_constants.begin()), 
        std::make_move_iterator(other.created_constants.end()));
}

ProgramBuilder& ProgramBuilder::mov(const OpT& dest, const OpT& src) {
    std::unique_ptr<Command> move = std::make_unique<class mov>(dest, src);
    sequence.push_back(std::move(move));

    return *this;
}

ProgramBuilder& ProgramBuilder::mov(const OpT& dest, dataT data) {
    ConstOp& cnst = create_const(data);
    mov(dest, cnst);

    return *this;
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

ProgramBuilder& ProgramBuilder::jmp(std::ptrdiff_t amount) {
    ConstOp& cnst_boolean = create_const(0);
    jmp(cnst_boolean, amount);

    return *this;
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

ProgramBuilder& ProgramBuilder::jmp_not(const OpT& condition, std::ptrdiff_t amount) {
    jmp(condition, 2);
    jmp(amount-1);

    return *this;
}

ProgramBuilder& ProgramBuilder::if_else(const OpT &condition, ProgramBuilder &if_true, ProgramBuilder &if_false) {
    jmp(condition, if_false.get_len() + 2); 
    append(if_false);
    jmp(if_true.get_len() + 1);
    append(if_true);

    return *this;
}

ProgramBuilder& ProgramBuilder::while_not_do(const OpT &condition, ProgramBuilder &action) {
    std::size_t len = action.get_len();
    jmp(condition, len + 2);
    append(action);
    jmp(-len - 1);

    return *this;
}