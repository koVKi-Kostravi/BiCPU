#include "Operands.hpp"
#include <cassert>

#ifndef COMMANDS_H
#define COMMANDS_H

class Processor;

class Command {
public:
    virtual void execute(Processor& proc) = 0;

    virtual ~Command() = default;
};

class mov : public Command {
private:
    OpT& dest;
    OpT& src;

    void execute(Processor& proc) override;

public:
    mov(OpT& dest, OpT& src) : dest(dest), src(src) {
        // just an "architecture" limitation
        assert( // cant write from memory to memory
            dynamic_cast<MemOp*>(&src) == nullptr // falis if src is MemOp 
            && dynamic_cast<MemOp*>(&dest) == nullptr // and dest is MemOp
        ); 
    };
};

class add : public Command {
    OpT& dest;
    OpT& addend;

    void execute(Processor& proc) override;

public:
    add(OpT& dest, OpT& addend) : dest(dest), addend(addend) {};
};

class hlt : public Command {
    void execute(Processor& proc) override;

public:
    hlt() = default;
};

#endif