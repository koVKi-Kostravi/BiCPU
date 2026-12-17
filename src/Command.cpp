#include "Command.hpp"
#include "Processor.hpp"
#include <cassert>
#include <string>


mov::mov(const OpT& dest, const OpT& src) : dest(dest), src(src) {
    //just "architectural" limitation: cant move from memory to memory
    assert(dest.which() != OpTypes::mem or src.which() != OpTypes::mem);
}

void mov::execute(Processor &proc) const {
    dataT val = proc.get(src);
    proc.write(dest, val);
    proc.jump(1);
}

void add::execute(Processor &proc) const {
    dataT val1 = proc.get(dest);
    dataT val2 = proc.get(addend);
    dataT result = val1 + val2;
    proc.write(dest, result);
    proc.jump(1);
}

void hlt::execute(Processor &proc) const {
    proc.halt();
}

std::string mov::to_string() const {
    return "mov: " + dest.to_string() + " <- " + src.to_string();
}

std::string add::to_string() const {
    return "add: " + dest.to_string() + " <- " + dest.to_string() + " + " + addend.to_string();
}

std::string hlt::to_string() const {
    return "hlt:";
}