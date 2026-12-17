#include "Operands.hpp"
#include <string>
#include <cstddef>

#ifndef COMMANDS_H
#define COMMANDS_H

class Processor;

//the only things that can affect processor, the program is an array of Command
class Command {
public:
    virtual void execute(Processor& proc) const = 0;

    virtual ~Command() = default;
    virtual std::string to_string() const = 0;
};

//move src into dest
class mov : public Command {
private:
    const OpT& dest;
    const OpT& src;

    void execute(Processor& proc) const override;

public:
    mov(const OpT& dest, const OpT& src);

    std::string to_string() const override;
};

//add addend to dest, leave in dest
class add : public Command {
private:
    const RegOp& dest;
    const OpT& addend;

    void execute(Processor& proc) const override;

public:
    add(const RegOp& dest, const ConstOp& addend) : dest(dest), addend(addend) {};
    add(const RegOp& dest, const RegOp& addend) : dest(dest), addend(addend) {};

    std::string to_string() const override;
};

//moves pointer in the command line (program) by amount if value stored in condition is 0
class jmp : public Command {
private:
    const OpT& condition;
    const std::ptrdiff_t amount;

    void execute(Processor& proc) const override;
public:
    jmp(const OpT& condition, std::ptrdiff_t amount) : condition(condition), amount(amount) {}

    std::string to_string() const override;
};

//halt the processor --- program finishes here
class hlt : public Command {
private:
    void execute(Processor& proc) const override;

public:
    hlt() = default;

    std::string to_string() const override;
};

class cmt : public Command {
private:
    std::string msg;

    void execute(Processor& proc) const override;

public:
    cmt(std::string msg) : msg(msg) {}

    std::string to_string() const override;
};

#endif