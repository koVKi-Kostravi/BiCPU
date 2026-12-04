#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include <cassert>
#include <string>

int main() {
    RegOp mon(1);
    RegOp duo(2);
    RegOp tri(3);
    RegOp qua(4);
    ConstOp two(2);
    mov cmd1(mon, two);
    mov cmd2(duo, two);
    mov cmd3(tri, two);
    mov cmd4(qua, two);
    add cmd5(mon, duo);
    add cmd6(tri, qua);
    add cmd7(mon, tri);
    hlt cmd8;
    Command* instruction_line[] = {&cmd1, &cmd2, &cmd3, &cmd4, &cmd5, &cmd6, &cmd7, &cmd8};
    Processor proc(instruction_line);
    proc.run();
    
    std::string expected = "0 8 2 4 2 0 0 0 0 0 0 0 0 0 0 0 ";
    std::string result = proc.print();
    assert(result == expected);

    std::cout << "all right\n";

    return 0;
}





