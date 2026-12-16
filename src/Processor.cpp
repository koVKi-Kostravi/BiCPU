#include "Command.hpp"
#include "Processor.hpp"

void Processor::run() {
    while(exit_code == 0 && is_in_bounds()) {
        log.observe_command(current_command());
        log.observe_reg(*this);
        log.observe_mem(*this);
        current_command().execute(*this);
    }
}

