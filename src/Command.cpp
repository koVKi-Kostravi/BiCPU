#include "Command.hpp"
#include "Processor.hpp"
#include <cassert>
#include <iostream>


mov::mov(const OpT& dest, const OpT& src) : dest(dest), src(src) {
    //just "architectural" limitation: cant move from memory to memory
    assert(dest.which() != OpTypes::mem or src.which() != OpTypes::mem);
}

void mov::execute(Processor &proc) const {
    dataT val = proc.get(src);
    proc.write(dest, val);
    proc.jump(1);

    std::cout << "in a move\n";
}

void add::execute(Processor &proc) const {
    dataT val1 = proc.get(dest);
    dataT val2 = proc.get(addend);
    dataT result = val1 + val2;
    proc.write(dest, result);
    proc.jump(1);

    std::cout << "in an add\n";
}

void hlt::execute(Processor &proc) const {
    proc.halt();

    std::cout << "in a halt\n";
}