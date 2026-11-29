#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include <cassert>


void Processor::run() {
    while(exit_code == 0) {
        (*instructionPtr)->execute(*this);
        instructionPtr++;
    }
}

void mov::execute(Processor &proc) {
    dataT val = proc.get(src);
    proc.write(dest, val);
}

void add::execute(Processor &proc) {
    dataT val1 = proc.get(dest);
    dataT val2 = proc.get(addend);
    dataT result = val1 + val2;
    proc.write(dest, result);
}

void hlt::execute(Processor &proc) {
    proc.halt();
}

dataT& RegOp::get_ref(Processor &proc) const {
    return proc.reg[dest];
}

dataT& MemOp::get_ref(Processor &proc) const {
    return  proc.mem[dest];
}

dataT RegOp::get(Processor &proc) const {
    return get_ref(proc);
}

dataT MemOp::get(Processor &proc) const {
    return get_ref(proc);
}

dataT ConstOp::get(Processor &proc) const {
    return data;
}

void RegOp::write(Processor &proc, dataT val) const {
    get_ref(proc) = val;
}

void MemOp::write(Processor &proc, dataT val) const {
    get_ref(proc) = val;
}

void ConstOp::write(Processor &proc, dataT val) const {
    std::string msg = "cannot write to const";
    throw std::invalid_argument(msg);
}



