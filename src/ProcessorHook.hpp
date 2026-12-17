#include <string>
#include <vector>

#ifndef PROCESSORHOOK_H
#define PROCESSORHOOK_H

class Processor;
class Command;

class ProcessorHook {
private:
    std::string log_reg;
    std::string log_mem;
    std::string log_position;
    std::string log_commands;

    static std::vector<std::string> split_lines(const std::string& s);

public:
    void observe_command(Command& command);
    void observe_reg(Processor& proc);
    void observe_mem(Processor& proc);
    void observe_ptr_position(Processor& proc);

    void print_command();
    void print_reg();
    void print_mem();

    void print() const ;

    ProcessorHook() = default;
};

#endif