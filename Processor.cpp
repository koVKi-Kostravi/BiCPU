#include "Command.hpp"
#include "Processor.hpp"

void Processor::run() {
    while(exit_code == 0) {
        instrucionLine.get_current().execute(*this);
    }
}