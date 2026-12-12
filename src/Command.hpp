#include "Operands.hpp"
#include <cassert>
// #include <iostream>

#ifndef COMMANDS_H
#define COMMANDS_H

class Processor;

class Command {
public:
    virtual void execute(Processor& proc) const = 0;

    virtual ~Command() = default;

    // virtual void print() = 0;
};

class mov : public Command {
private:
    const OpT& dest;
    const OpT& src;

    void execute(Processor& proc) const override;

public:
    mov(const OpT& dest, const OpT& src) : dest(dest), src(src) {
        // just an "architecture" limitation
        assert( // cant write from memory to memory
            dynamic_cast<const MemOp*>(&src) == nullptr // falis if src is MemOp 
            && dynamic_cast<const MemOp*>(&dest) == nullptr // and dest is MemOp
        ); //TODO: change to static_assert-style check
    };

    // void print() override {
    //     std::cout << "this is move\n";
    // }
};

class add : public Command {
    const RegOp& dest;
    const OpT& addend;

    void execute(Processor& proc) const override;

public:
    add(const RegOp& dest, const OpT& addend) : dest(dest), addend(addend) {};

    // void print() override {
    //     std::cout << "this is an add\n";
    // }
};

class hlt : public Command {
    void execute(Processor& proc) const override;

public:
    hlt() = default;

    // void print() override {
    //     std::cout << "this is a halt\n";
    // }
};

#endif