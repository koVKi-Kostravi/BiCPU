#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include "ProgramBuilder.hpp"
#include <cassert>
// #include <string>

int main() {
    ProgramBuilder program;
    program
        .mov(r0, 10)
        .while_not_do(r0, ProgramBuilder()
            .add(r0, -1)
            .add(r1, r0)
        )      
        .hlt();

    program.print();
    
    Processor proc(program);
    proc.run();
    proc.print();

    return 0;
}





