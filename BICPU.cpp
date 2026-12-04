#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include "InstructionLine.hpp"
#include <cassert>
// #include <string>
#include <iostream>


int main() {
    InstructionLine line;
    line
        .mov(r0, 2)
        .mov(r1, 2)
        .mov(r2, 2)
        .mov(r3, 2)
        .add(r0, r1)
        .add(r2, r3)
        .add(r0, r2)
        .hlt();
    
    Processor proc(line);
    proc.run();
    std::cout << proc.print() << "\n";
    // std::string expected = "0 8 2 4 2 0 0 0 0 0 0 0 0 0 0 0 ";
    // std::string result = proc.print();
    // assert(result == expected);

    // std::cout << "all right\n";

    return 0;
}





