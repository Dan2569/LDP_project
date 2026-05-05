#ifndef HPP
#define HPP

#include <iostream>
#include <string>
#include <cstdint>
#include <cmath> 
#include <sstream>
#include <cctype>
#include <array>

//main.cpp
extern uint16_t a,b,c,d ;
extern uint16_t* pointer_a;
extern uint16_t* pointer_b ;
extern uint16_t* pointer_c ;
extern uint16_t* pointer_d ;
extern const std::string ABCD ;
std::string parse_opcode(const std::string& instr);
std::array<std::string, 2> parse_operand(const std::string& instr);
uint16_t satured(uint16_t nbre1);
uint16_t choice_register(std::string& letter,uint16_t a,uint16_t b,uint16_t c,uint16_t d) ;
void sub_register(std::array<std::string, 2> letter);
void add_register(std::array<std::string, 2>  letter);
void set_register(std::array<std::string,2> letter);
void exec(const std::string& program_path);


//memory.cpp
extern uint8_t sp; // Pourquoi faut-il mettre extern
uint16_t read(unsigned char address);
void write(unsigned char value, unsigned short address);
void push(unsigned short value);
uint16_t pop();
#endif