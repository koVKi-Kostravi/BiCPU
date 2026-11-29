#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include <cassert>

dataT& RegOp::operator*() {
    assert(dest < reg_size);
    return proc.write_reg(dest);
}

dataT RegOp::operator*() const {
    assert(dest < reg_size);
    return proc.read_reg(dest);
}

dataT& MemOp::operator*() {
    assert(dest < mem_size);
    return proc.write_mem(dest);
}

dataT MemOp::operator*() const {
    assert(dest < mem_size);
    return proc.read_mem(dest);
}

void mov::move(RegOp &dest, dataT data) {
    *dest = data;
}

void mov::move(RegOp &dest, const DestOp &src) {
    *dest = *src;
}

void mov::move(MemOp &dest, const RegOp &src) {
    *dest = *src;
}

void Processor::run() {
    while(!exit_code) {
        instructionPtr->execute();
    }
}

void mov::execute() {
    std::visit(*this, op1, op2);
}