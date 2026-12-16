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
};

class mov : public Command {
private:
    const OpT& dest;
    const OpT& src;

    void execute(Processor& proc) const override;

public:
    mov(const OpT& dest, const OpT& src);
};

class add : public Command {
    const RegOp& dest;
    const OpT& addend;

    void execute(Processor& proc) const override;

public:
    add(const RegOp& dest, const OpT& addend) : dest(dest), addend(addend) {};
};

class hlt : public Command {
    void execute(Processor& proc) const override;

public:
    hlt() = default;
};

#endif