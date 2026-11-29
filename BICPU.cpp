#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include <cassert>
#include <iostream>


void Processor::run() {
    while(exit_code == 0) {
        (*instructionPtr)->execute(*this);
        instructionPtr++;
    }
}

void mov::execute(Processor &proc) {
    dataT val = proc.get(src);
    proc.write(dest, val);
    std::cout << "written" << val << "\n";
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



