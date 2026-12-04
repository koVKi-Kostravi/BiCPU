#include <cstddef>
#include <cassert>


#ifndef OPERANDS_H
#define OPERANDS_H

class Processor;

using dataT = int;
using ptrT = std::size_t;

constexpr ptrT reg_size = 16;
constexpr ptrT vars_size = 16;
constexpr ptrT mem_size = 128;

struct OpT {
public: 
    virtual ~OpT() = default;

    virtual dataT _get(Processor& proc) const = 0;
    virtual void _write(Processor& proc, dataT val) const = 0;

protected:

};

class RegOp : public OpT {
public:
    RegOp(ptrT dest) : dest(dest) {
        assert(dest < reg_size);
    }

    dataT _get(Processor& proc) const override;
    void _write(Processor& proc, dataT val) const override;

private:
    inline dataT& _get_ref(Processor& proc) const;

    const ptrT dest;
};

class MemOp : public OpT {
public:
    MemOp(ptrT dest) : dest(dest) {
        assert(dest < mem_size);
    }

    dataT _get(Processor& proc) const override;
    void _write(Processor& proc, dataT val) const override;

private:
    dataT& _get_ref(Processor& proc) const;

    const ptrT dest;
};

class ConstOp : public OpT {
private:
    const dataT data;

public:
    explicit ConstOp();

    ConstOp(dataT data) : data(data) {}

    dataT _get(Processor& proc) const override;
    void _write(Processor& proc, dataT val) const override;
};

#endif