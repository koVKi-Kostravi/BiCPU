#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include "ProgramBuilder.hpp"
#include <cassert>
// #include <string>

int main() {
    ProgramBuilder program;
    program
        .mov(r0, 0)
        .if_else(r0, 
            ProgramBuilder().cmt("true"), 
            ProgramBuilder().cmt("false")
        )
        .hlt();

    program.print();
    
    Processor proc(program);
    proc.run();
    proc.print();

    return 0;
}





