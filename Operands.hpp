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
    // virtual dataT& operator*();
    // virtual dataT operator*() const;

    // virtual dataT read(); //should be const

    // virtual void write(dataT data); //should be const 

    virtual ptrT get() const {
        return dest;
    }

protected:
    const ptrT dest;

    OpT(ptrT dest) : dest(dest) {}
};

class RegOp : public OpT {
public:
    RegOp(ptrT dest) : OpT(dest) {
        assert(dest < reg_size);
    }

    // dataT read() const override;
    // void write(dataT data) override;
};

class MemOp : public OpT {
public:
    explicit MemOp();

    MemOp(ptrT dest) : OpT(dest) {
        assert(dest < mem_size);
    }
    // dataT read() const override;
    // void write(dataT data) override;
};

class ConstOp : public OpT {
private:
    const dataT data;

    // dataT read() override {
    //     return data;
    // }

    // void write(dataT data) override {
    //     std::string msg = "Cant write to a constant";
    //     throw std::invalid_argument(msg);
    // }


public:
    explicit ConstOp();

    dataT get_data() {
        return data;
    }

    ConstOp(dataT data) : data(data), OpT(-1) {}
};

#endif