#include "Memory.hpp"
#include <iostream>
#include <cstdint>

//Push the value on the stack and incremente the pointer
void Memory::push(uint16_t value){
    if (sp + 1 >= 16) { 
        std::exit(1);
    }

    (*this)[sp] = value; //appelle l’opérateur [] sur l’objet actuel
    //Pourquoi MEM[sp] = value
    sp += 2;
}

//Pop the value on the stack and decremente the pointer
uint16_t Memory::pop() {
    if (sp + 1 < 2) { 
        std::exit(1);
    }
    uint16_t result;
    sp -=  2;
    result = (*this)[sp];
    return result;
}