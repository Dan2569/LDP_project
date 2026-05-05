#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdint>
#include <algorithm>
#include "daniel2.hpp"

//Exctracting of the line from the file and declarating a variable holding the opcode
std::string parse_opcode(const std::string& instr){
    std::string opcode;
    for (char c : instr) {
            if (isspace(c)) {
                break;
            }else {
                opcode += std::string(1,c);
            }
    }
    return opcode;
}

//Exctracting of the line from the file and declarating a variable holding the operand
uint16_t parse_operand(const std::string& instr){
    uint16_t operande;
    std::istringstream iss(instr);
    std::string texte;
    iss >>texte >> operande;
    return operande;
}

//Check if the operand is below 2**16 bits
uint16_t satured(uint16_t nbre1) {
    const uint16_t mi = 0;
    const uint16_t ma = 65535;
    uint16_t  maximun = std::max(nbre1,mi);
    uint16_t minimum = std::min(maximun,ma);
    return minimum;
}

//Execute the program in the texte filed 'program_path'
void exec(const std::string& program_path){
    std::string ligne;
    std::ifstream fichier(program_path);
    uint16_t registre = 0;
    //Loop interpreting the file with opcodes and operands
    while (std::getline(fichier, ligne)) {
        std::string opcode = parse_opcode(ligne);
        uint16_t operande = parse_operand(ligne);
        satured(operande);
        if (opcode == "SET") {
            registre = operande;
        }else if (opcode == "ADD") {
            if ((int)operande+registre > 65535){
                registre = (uint16_t) 65535;
            }else {
                registre += operande;
            }
        }else if (opcode == "SUB") {
            if (operande> registre) {
                registre = (uint16_t) 0;
            } else {
                registre -= operande;
            }
        }else if (opcode == "PRINT") {
            std::cout << registre << std::endl;
        }else if (opcode == "IFNZ") {
            if (registre == 0){
                std::getline(fichier, ligne);
            }
        //Opcode not implemented
        }else if (opcode != "") {
            std::cout << "This opcode is not supported" << std::endl;
            break;
        }
    }
    registre = 0;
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

