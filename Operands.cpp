#include "Command.hpp"
#include "Operands.hpp"
#include "Processor.hpp"
#include <cassert>

dataT& RegOp::_get_ref(Processor &proc) const {
    return proc.get_reg(dest);
}

dataT& MemOp::_get_ref(Processor &proc) const {
    return  proc.get_mem(dest);
}

dataT RegOp::_get(Processor &proc) const {
    return _get_ref(proc);
}

dataT MemOp::_get(Processor &proc) const {
    return _get_ref(proc);
}

dataT ConstOp::_get(Processor &proc) const {
    return data;
}

void RegOp::_write(Processor &proc, dataT val) const {
    _get_ref(proc) = val;
}

void MemOp::_write(Processor &proc, dataT val) const {
    _get_ref(proc) = val;
}

void ConstOp::_write(Processor &proc, dataT val) const {
    std::string msg = "cannot write to const";
    throw std::invalid_argument(msg);
}