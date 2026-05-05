#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <iostream>

//ProxyMemory use tu surchage the opérator 
class ProxyMemory {
    private:
        uint8_t* pointer;
    public:
        inline ProxyMemory(uint8_t* array){
            pointer= array;
        }
        //Reading for the assignation
        operator uint16_t() const{
            uint16_t low = pointer[0];
            uint16_t high= pointer[1];
            uint16_t result = (high << 8) | low;
            return result;
        }

        //Writing in the array
        void operator=(const uint16_t value) {
            uint16_t low = value & 0xFF ;
            uint16_t high = (value>>8) & 0xFF ;
            pointer[0] = low; 
            pointer[1] = high;
        }

    };


class Memory {
    private:
        uint8_t* MEM;
        int sp=0; // it will be used as an index for MEM
    public:
        //Creation of the array where nbits is the exposant of 2
        inline Memory(uint8_t nbits){
            int length = 1 << nbits;
            MEM = new uint8_t[length];
        }
        //Release the memory
        inline ~Memory(){
            delete[] MEM;
        }
        //Allow to write inside the array
        inline ProxyMemory operator[](size_t index){
            return ProxyMemory((&MEM[index])); 
        }
        //Decleration of functions;
        uint16_t pop();
        void push(uint16_t value);
    };

#endif