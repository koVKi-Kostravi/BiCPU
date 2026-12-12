#include "Command.hpp"
#include "Processor.hpp"

void Processor::run() {
    while(exit_code == 0 && is_in_bounds()) {
        sequence.get_current().execute(*this);
    }
}