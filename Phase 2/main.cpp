#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdint>
#include <cctype>
#include <algorithm>
#include <array>
#include "main.hpp"

uint16_t a,b,c,d = 0;
uint16_t* pointer_a = &a;
uint16_t* pointer_b = &b;
uint16_t* pointer_c = &c;
uint16_t* pointer_d = &d;
const std::string ABCD = "abcd";
uint16_t* tab_pointer[4] = {pointer_a,pointer_b,pointer_c,pointer_d};

//Exctracting of the line from the file and declarating a variable holding the opcode
std::string parse_opcode(const std::string& instr){
    std::string opcode;
    bool stop = true;
    for (char c : instr) {
            if (isspace(c) && stop) {
                stop = false;
            }else if (stop) {
                opcode += std::string(1,c);
            }
    }
    return opcode;
}

//Exctracting of the line from the file and declarating a variable holding the operand
std::array<std::string, 2> parse_operand(const std::string& instr){
    std::istringstream iss(instr);
    std::string operand;
    std::string third;
    std::string texte;
    iss >>texte >> operand;
    if (iss >> third){
        std::string tab[2] = {operand,third};
    }else{
        third = "None";
    }
    return {operand,third};
}

//Check if the operand is below 2**16 bits
uint16_t satured(uint16_t nbre1) {
    const uint16_t mi = 0;
    const uint16_t ma = 65535;
    uint16_t  maximun = std::max(nbre1,mi);
    uint16_t minimum = std::min(maximun,ma);
    return minimum;
}
//Choose the value of the register from the operand
uint16_t choice_register(std::string& letter,uint16_t a,uint16_t b,uint16_t c,uint16_t d) {
    uint16_t res;
    if (letter == "a"){
        res = a;
    }else if( letter == "b"){
        res = b;
    }else if (letter == "c"){
        res = c;
    }else if (letter == "d"){
        res = d;
    }
    return res;
}
//Do the substraction between the register and the value or between 2 register
void sub_register(std::array<std::string, 2> letter){
    if (isdigit(letter[1][0])){
        int result;
        for (size_t i= 0; i < ABCD.length(); ++i) {
            if (letter[0] == std::string(1,ABCD[i])){
                if (std::stoi(letter[1]) > choice_register(letter[0],a,b,c,d)){
                    *tab_pointer[i] =  0;
                }else {
                    result = std::stoi(letter[1]);
                    *tab_pointer[i] -= (uint16_t) result;
                }
            }
        }
    }else {
        uint16_t result;
        for (size_t i=0 ;i< ABCD.length();++i){
            if (letter[0] == std::string(1,ABCD[i])){
                result = choice_register(letter[1],a,b,c,d);
                if (result > *tab_pointer[i]) {
                    *tab_pointer[i] = 0;
                }else{
                    *tab_pointer[i] -= result;
                }
            }
        }
    }
}
//Do the addition between the register and the value or between 2 register
void add_register(std::array<std::string, 2>  letter){
    if (isdigit(letter[1][0])){
        int result;
        for (size_t i= 0; i < ABCD.length(); ++i) {
            if (letter[0] == std::string(1,ABCD[i])){
                result = std::stoi(letter[1]);
                if ((int)result+*tab_pointer[i] > 65535){
                    *tab_pointer[i] =  65535;
                }else {
                    *tab_pointer[i] += (uint16_t) result;
                }
            }
        }
    }else {
        uint16_t result;
        for (size_t i=0 ;i< ABCD.length();++i){
            if (letter[0] == std::string(1,ABCD[i])){
                result = choice_register(letter[1],a,b,c,d);
                if (result+ *tab_pointer[i]> 65535) {
                    *tab_pointer[i] = 65535;
                }else{
                    *tab_pointer[i] += result;
                }
            }
        }
    }
}
//Set the register with the value or define with an other register
void set_register(std::array<std::string,2> letter){
    if (isdigit(letter[1][0])){
        int result;
        for (size_t i= 0; i < ABCD.length(); ++i) {
            if (letter[0] == std::string(1,ABCD[i])){
                result = satured(std::stoi(letter[1]));
                *tab_pointer[i] = (uint16_t) result;
            }
        }
    }else {
        uint16_t result;
        for (size_t i=0 ;i< ABCD.length();++i){
            if (letter[0] == std::string(1,ABCD[i])){
                result = satured(choice_register(letter[1],a,b,c,d));
                *tab_pointer[i] = result;
            }
        }
    }
}

//Execute the program in the texte filed 'program_path'
void exec(const std::string& program_path){
    std::string ligne;
    std::ifstream fichier(program_path);
    //Loop interpreting the file with opcodes and operands
    while (std::getline(fichier, ligne)) {
        std::string opcode = parse_opcode(ligne);
        std::array<std::string, 2> res = parse_operand(ligne);
        if (res[1] == "None"){
            if (opcode == "PRINT") {
                std::cout << choice_register(res[0],a,b,c,d) << std::endl;
            }else if (opcode == "IFNZ") {
                if (choice_register(res[0],a,b,c,d) == 0) {
                    std::getline(fichier, ligne);
                }
            }
            // Pushes the value of r onto the stack 
            else if (opcode == "PUSH"){
                push(choice_register(res[0],a,b,c,d));
            }
            // Pops a value from the stack into r  
            else if (opcode == "POP"){
                uint16_t result = pop();
                for (size_t i = 0; i < ABCD.length();++i){
                    if (res[0] == std::string(1,ABCD[i])){
                        *tab_pointer[i] = result;
                    }
                }
            }
        }
        else if (opcode == "SET"){
            set_register(res);
        }else if (opcode == "ADD"){
            add_register(res);
        }else if (opcode == "SUB"){
            sub_register(res);
        }
        // Stores the value of r at address a
        else if(opcode=="STORE"){
            signed int address = std::stoi(res[0]);
            if (address < 0 || address >= 256){
                std::exit(1);
            }

            write((uint8_t)std::stoi(res[0]),choice_register(res[1],a,b,c,d));
        }
        // Loads the data at address a into r
        else if (opcode == "LOAD"){
            uint16_t result;
            signed int address = std::stoi(res[0]);
            if (address < 0 || address >= 256){
                std::exit(1);
            }
            result = read(address);
            for (size_t i = 0; i < ABCD.length();++i){
                if (res[1] == std::string(1,ABCD[i])){
                    *tab_pointer[i] = result;
                }
            }
            
        }
    }
}
    
//Contains the function exec and the argument in order to execute the file
int main(int argc, char* argv[]) {
    //If the file is not there, an error will appear
    if (argc < 2) {
        std::cout << "Error: You must insert a file" << std::endl;
    } else {
        exec(argv[1]);
    }
    return 0;
}