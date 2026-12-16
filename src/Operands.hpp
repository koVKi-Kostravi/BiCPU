#include <cstddef>
#include <cassert>
#include <string>


#ifndef OPERANDS_H
#define OPERANDS_H

class Processor;

using dataT = int;
using ptrT = std::size_t;

constexpr ptrT reg_size = 4;
constexpr ptrT vars_size = 16;
constexpr ptrT mem_size = 16;

//for checking which OpT is passed using OpTypes which()
enum class OpTypes {
    reg,
    mem,
    cnst
};

/*used as only operand in Processor actions(Command) 
comes in three flavors: 
    Reg --- for accessing register
    Mem --- for accessing memory
    Const --- for passing constants into program
*/
struct OpT {
private:
    //used for Processor::get(...) and Processor::write(...)
    friend class Processor;
    virtual dataT _get(Processor& proc) const = 0;
    virtual void _write(Processor& proc, dataT val) const = 0;

    friend class mov;
    virtual OpTypes which() const = 0;
 
public: 
    virtual ~OpT() = default;

    //used for hook
    virtual std::string to_string() const = 0;
};

class RegOp : public OpT {
private:
    const ptrT dest;

    dataT& _getRef(Processor& proc) const;
    dataT _get(Processor& proc) const override;
    void _write(Processor& proc, dataT val) const override;
    OpTypes which() const override { return OpTypes::reg; }

public:
    RegOp(ptrT dest) : dest(dest) {
        assert(dest < reg_size);
    }

    std::string to_string() const override {
        return "r" + std::to_string(dest);
    }

};

class MemOp : public OpT {
private:
    const ptrT dest;

    dataT _get(Processor& proc) const override;
    void _write(Processor& proc, dataT val) const override;
    dataT& _get_ref(Processor& proc) const;
    OpTypes which() const override { return OpTypes::mem; }

public:
    MemOp(ptrT dest) : dest(dest) {
        assert(dest < mem_size);
    }

    std::string to_string() const override {
        return "m" + std::to_string(dest);
    }
};

class ConstOp : public OpT {
private:
    const dataT data;

    dataT _get(Processor&) const override;
    void _write(Processor& proc, dataT val) const override;
    OpTypes which() const override { return OpTypes::cnst; }

public:
    ConstOp(dataT data) : data(data) {}

    std::string to_string() const override {
        return std::to_string(data);
    }
};

//defining OpT for all the registers and memory so you dont have to do it every time you want to access some register or memory
inline const RegOp r0(0);
inline const RegOp r1(1);
inline const RegOp r2(2);
inline const RegOp r3(3);
inline const MemOp m0(0);
inline const MemOp m1(1);
inline const MemOp m2(2);
inline const MemOp m3(3);
inline const MemOp m4(4);
inline const MemOp m5(5);
inline const MemOp m6(6);
inline const MemOp m7(7);
inline const MemOp m8(8);
inline const MemOp m9(9);
inline const MemOp m10(10);
inline const MemOp m11(11);
inline const MemOp m12(12);
inline const MemOp m13(13);
inline const MemOp m14(14);
inline const MemOp m15(15);

#endif