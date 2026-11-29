#include <cstddef>
#include <variant>
#include <cassert>

#ifndef OPERANDS_H
#define OPERANDS_H

class Processor;

using dataT = int;
using ptrT = std::size_t;

constexpr ptrT reg_size = 16;
constexpr ptrT vars_size = 16;
constexpr ptrT mem_size = 128;

struct DestOp {
public: 
    virtual ~DestOp() = default;
    virtual dataT& operator*();
    virtual dataT operator*() const;

protected:
    explicit DestOp(Processor& proc);
    static Processor& proc;
    const ptrT dest;

private:
    ptrT get() const {
        return dest;
    };
};

struct RegOp : DestOp {
    dataT& operator*() override;
    dataT operator*() const override;
};

struct MemOp : DestOp {
    dataT& operator*() override;
    dataT operator*() const override;
};

using OpT = std::variant<dataT, RegOp, MemOp>;

#endif