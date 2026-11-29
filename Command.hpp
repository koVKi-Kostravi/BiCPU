#include "Operands.hpp"
#include <stdexcept>
#include <string>
#include <typeinfo>

#ifndef COMMANDS_H
#define COMMANDS_H

class Processor;

class Command {
public:
    virtual void execute();
};

class mov : Command {
private:
    OpT op1;
    OpT op2;
    void execute() override;

    void move(RegOp& dest, dataT data);
    void move(MemOp& dest, RegOp const& src);
    void move(RegOp& dest, DestOp const& src);

public:
    //signature is like this to prevent moving from MemOp to MomOp
    template<typename Dest, typename Src>
    void operator()(Dest& dest,Src& src) {
        if constexpr      (std::is_same_v<Dest, RegOp> && std::is_same_v<Src, dataT>)      move(dest, src);  
        else if constexpr (std::is_same_v<Dest, MemOp> && std::is_same_v<Src, RegOp>)      move(dest, src); 
        else if constexpr (std::is_same_v<Dest, RegOp> && std::is_base_of_v<DestOp, Src>)  move(dest, src);  
        else {
            std::string msg = "TypeError: expected 'RegOp <- data or RegOp <- DestOp or MemOp <- RegOp' but got '" + 
            std::string(typeid(Dest).name()) + " <- " + std::string(typeid(Src).name()) + "'";
            throw std::invalid_argument(msg);
        }
    }
};

class add : Command {
    OpT op1;
    OpT op2;
};

#endif