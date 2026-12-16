#include "Operands.hpp"
#include "Processor.hpp"
#include <string>
#include <stdexcept>

dataT& RegOp::_getRef(Processor &proc) const {
    return proc.get_reg(dest);
}

dataT& MemOp::_get_ref(Processor &proc) const {
    return  proc.get_mem(dest);
}

dataT RegOp::_get(Processor &proc) const {
    return _getRef(proc);
}

dataT MemOp::_get(Processor &proc) const {
    return _get_ref(proc);
}

dataT ConstOp::_get(Processor&) const {
    return data;
}

void RegOp::_write(Processor &proc, dataT val) const {
    _getRef(proc) = val;
}

void MemOp::_write(Processor &proc, dataT val) const {
    _get_ref(proc) = val;
}

void ConstOp::_write(Processor&, dataT) const {
    std::string msg = "cannot write to const";
    throw std::invalid_argument(msg);
}