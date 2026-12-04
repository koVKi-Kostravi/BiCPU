#include <cstddef>
#include <cassert>


#ifndef OPERANDS_H
#define OPERANDS_H

class Processor;

using dataT = int;
using ptrT = std::size_t;

constexpr ptrT reg_size = 4;
constexpr ptrT vars_size = 16;
constexpr ptrT mem_size = 16;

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

const RegOp r0(0);
const RegOp r1(1);
const RegOp r2(2);
const RegOp r3(3);
const MemOp m0(0);
const MemOp m1(1);
const MemOp m2(2);
const MemOp m3(3);
const MemOp m4(4);
const MemOp m5(5);
const MemOp m6(6);
const MemOp m7(7);
const MemOp m8(8);
const MemOp m9(9);
const MemOp m10(10);
const MemOp m11(11);
const MemOp m12(12);
const MemOp m13(13);
const MemOp m14(14);
const MemOp m15(15);

#endif