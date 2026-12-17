#include "ProcessorHook.hpp"
#include "Processor.hpp"
#include "Command.hpp"
#include <iostream>
#include <sstream>
#include <string>

void ProcessorHook::observe_command(Command &command) {
    log_commands += command.to_string() += "\n";
}

void ProcessorHook::observe_reg(Processor& proc) {
    log_reg += proc.reg_to_string() += "\n";
}

void ProcessorHook::observe_mem(Processor &proc) {
    log_mem += proc.mem_to_string() += "\n";
}

void ProcessorHook::observe_ptr_position(Processor &proc) {
    log_position += std::to_string(proc.ptr_position()) += "\n";
}

void ProcessorHook::print_command() {
    std::cout << log_commands + "\n";
}

void ProcessorHook::print_reg() {
    std::cout << log_reg + "\n";
}

void ProcessorHook::print_mem() {
    std::cout << log_mem + "\n";
}

std::vector<std::string> ProcessorHook::split_lines(const std::string& s) {
    std::vector<std::string> lines;
    std::istringstream iss(s);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }
    return lines;
}

void ProcessorHook::print() const {
    auto reg = split_lines(log_reg);
    auto mem = split_lines(log_mem);
    auto pos = split_lines(log_position);
    auto cmd = split_lines(log_commands);

    assert(reg.size() == mem.size() and mem.size() == cmd.size() and cmd.size() == pos.size());

    for (std::size_t i = 0; i < reg.size(); ++i) {
        std::cout << reg[i] << "\t" << mem[i] << "\t" << "[" << pos[i] << "]" << cmd[i] << '\n';
    }
}
