#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include "ProgramBuilder.hpp"
#include <cassert>
// #include <string>

int main() {
    ProgramBuilder program;
    program
        .mov(r0, 2)
        .mov(r1, 2)
        .mov(r2, 2)
        .mov(r3, 2)
        .cmt("comment")
        .jmp(0, 2)
        .add(r0, r1)
        .add(r2, r3)
        .add(r0, r2)
        .hlt();
    
    Processor proc(program);
    proc.run();
    proc.print();

    return 0;
}





