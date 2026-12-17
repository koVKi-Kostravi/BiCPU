#include "Command.hpp"
#include "Processor.hpp"
#include "ProgramBuilder.hpp"

void Processor::run() {
    while(exit_code == 0 && is_in_bounds()) {
        log.observe_command(current_command());
        log.observe_reg(*this);
        log.observe_mem(*this);
        log.observe_ptr_position(*this);
        current_command().execute(*this);
    }
}

Processor::Processor(ProgramBuilder& built_program) {
    sequence = std::move(built_program.sequence);
    created_constants = std::move(built_program.created_constants);
} 