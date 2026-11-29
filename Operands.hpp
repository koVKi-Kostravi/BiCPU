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

    virtual dataT get(Processor& proc) const = 0;
    virtual void write(Processor& proc, dataT val) const = 0;

protected:
    const ptrT dest;

    OpT(ptrT dest) : dest(dest) {}
};

class RegOp : public OpT {
public:
    RegOp(ptrT dest) : OpT(dest) {
        assert(dest < reg_size);
    }

    dataT get(Processor& proc) const override;
    void write(Processor& proc, dataT val) const override;

private:
    dataT& get_ref(Processor& proc) const;
};

class MemOp : public OpT {
public:
    MemOp(ptrT dest) : OpT(dest) {
        assert(dest < mem_size);
    }

    dataT get(Processor& proc) const override;
    void write(Processor& proc, dataT val) const override;

private:
    dataT& get_ref(Processor& proc) const;
};

class ConstOp : public OpT {
private:
    const dataT data;

public:
    explicit ConstOp();

    ConstOp(dataT data) : data(data), OpT(-1) {}

    dataT get(Processor& proc) const override;
    void write(Processor& proc, dataT val) const override;
};

#endif