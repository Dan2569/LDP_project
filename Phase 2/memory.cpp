#include <iostream>
#include <cstdint>
#include <cmath> 
#include "main.hpp"

const int LENGTH = 1 << 8;
uint8_t memory[LENGTH];
uint8_t sp = 0;

//Read the value at the address and address+1
uint16_t read(uint8_t address) {
    uint16_t low = memory[address];
    uint16_t high= memory[address+1];
    uint16_t result = (high << 8) | low;
    return result;
}

//Write the value in little endian at  the  address and address+1
void write(uint8_t address, uint16_t value) {
    uint16_t low = value & 0xFF ;
    uint16_t high = (value>>8) & 0xFF ;
    memory[address] = low; 
    memory[address + 1] = high;
}

//Push the value on the stack and incremente the pointer
void push(uint16_t value) {
    if (sp + 1 >= 16) { 
        std::exit(1);
    }
    write(sp,value);
    sp += 2;
}

//Pop the value on the stack and decremente the pointer
uint16_t pop() {
    uint16_t result;
    if (sp + 1 < 2) { 
        std::exit(1);
    }
    sp -=  2;
    result = read(sp);
    return result;
}