#ifndef HPP
#define HPP

#include <iostream>
#include <string>
#include <cstdint>

std::string parse_opcode(const std::string& instr);

uint16_t parse_operand(const std::string& instr);

uint16_t satured(uint16_t nbre1);

void exec(const std::string& program_path);

#endif