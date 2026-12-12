#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include "InstructionSequence.hpp"
#include <cassert>
// #include <string>
#include <iostream>


int main() {
    InstructionSequence program;
    program
        .mov(r0, 2)
        .mov(r1, 2)
        .mov(r2, 2)
        .mov(r3, 2)
        .add(r0, r1)
        .add(r2, r3)
        .add(r0, r2)
        .hlt();
    
    Processor proc(program);
    proc.run();
    std::cout << proc.print() << "\n";

    return 0;
}





