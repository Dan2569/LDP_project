#include "Instruction.hpp"

#include <cstdint>
#include <fstream>
#include <sstream>
#include <iostream>

//All the instruction of the opcode implemented
Opcode parse_opcode(const std::string& word){
        Opcode res;
        if (word == "SETr"){ 
                res = Opcode::SETr;
        }else if (word == "ADDr"){
                res = Opcode::ADDr;
        }else if (word == "SUBr"){
                res = Opcode::SUBr;
        }else if (word == "SETv"){
                res = Opcode::SETv;
        }else if (word == "ADDv"){
                res = Opcode::ADDv;
        }else if (word == "SUBv"){
                res = Opcode::SUBv;
        }else if (word == "PRIN"){
                res = Opcode::PRINT;
        }else if (word == "IFNZ"){
                res = Opcode::IFNZ;
        }else if (word == "PUSH"){
                res = Opcode::PUSH;
        }else if (word == "POP "){
                res = Opcode::POP;
        }else if (word == "LOAD"){
                res = Opcode::LOAD;
        }else if (word == "STOR"){
                res = Opcode::STORE;
        }else{ // An edge case has been considered 
                std::cout<< "Instruction not implemented" << std::endl;
                std::exit(1);
        }
        return res;
}

//Check if the type of the operand is numeric or register
Operand* parse_operand(const std::string& word){
        Operand* op = new Operand ;
        if(std::isdigit(word[0])){
                op->type = OperandType::NUMERIC ;
                if (std::stoi(word) > 65535) {// An edge case has been considered 
                        std::cout<< "The operand is too big for the register" << std::endl;
                        std::exit(1);
                }
                op->parse = std::stoi(word);
        }else{
                op->type = OperandType::REGISTER ;
                if (word[0] > 'd') {// An edge case has been considered 
                        std::cout<< "The register is not implemented" << std::endl;
                        std::exit(1);
                }
                op->parse = word[0] - 'a'; // Index to know its which register
        }
        return op;
}

//The constructor that parses the operands and the opcode for one ligne
Instruction::Instruction(const std::string& raw)
        : opcode(parse_opcode(raw.substr(0, 4))) { 
        std::istringstream iss(raw);
        std::string word1, word2, word3;
        iss >> word1 >> word2 >> word3;
        operands[0] = parse_operand(word2);
        operands[1] = parse_operand(word3);
}
