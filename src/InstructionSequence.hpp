#include "Command.hpp"
#include "Operands.hpp"
#include <cstddef>
#include <vector>
#include <memory>

#ifndef INSTRUCTIONSEQUENCE_H
#define INSTRUCTIONSEQUENCE_H

class InstructionSequence {
private:
    std::vector<std::unique_ptr<Command>> sequence = {};
    std::vector<std::unique_ptr<ConstOp>> created_constants = {};
    std::size_t position = 0;

    ConstOp& create_const(dataT data) {
        std::unique_ptr<ConstOp> cnst = std::make_unique<ConstOp>(data);
        created_constants.push_back(std::move(cnst));
        
        return *created_constants.back();
    }

protected:
    friend class Processor;

    bool is_in_bounds() const {
        return position < sequence.size();
    }

public:
    Command& get_current() const {
        // (*line.at(position)).print();
        // std::cout << "got at" << position << "\n";
        return *sequence.at(position);
    }

    InstructionSequence& mov(const OpT& dest, const OpT& src) {
        std::unique_ptr<Command> move = std::make_unique<class mov>(dest, src);
        sequence.push_back(std::move(move));

        // std::cout << "adding a mov\n";
        return *this;
    }

    InstructionSequence& mov(const OpT& dest, dataT data) {
        ConstOp& cnst = create_const(data);
        return mov(dest, cnst);
    }

    InstructionSequence& add(const RegOp& dest, const OpT& addend) {
        std::unique_ptr<Command> add = std::make_unique<class add>(dest, addend);
        sequence.push_back(std::move(add));

        // std::cout << "adding an add\n";
        return *this;
    }

    InstructionSequence& add(const RegOp& dest, dataT data) {
        ConstOp& cnst = create_const(data);
        return add(dest, cnst);
    }

    InstructionSequence& hlt() {
        std::unique_ptr<Command> halt = std::make_unique<class hlt>();
        sequence.push_back(std::move(halt));

        // std::cout << "adding a halt\n";
        return *this;
    }

    // void print() {
    //     for (std::size_t i = 0; i < line.size(); ++i) {
    //         (*line[i]).print(); 
    //         std::cout << "at" << i << "\n";
    //     }
    // }

    void jump(std::size_t amount) {
        position += amount;
    }

};

#endif 