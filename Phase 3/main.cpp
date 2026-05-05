#include "Register.hpp"
#include "Instruction.hpp"
#include "Memory.hpp"

#include <cstdint>
#include <iostream>
#include <fstream>

void exec(const std::string& program_path){
	std::string ligne;
    std::ifstream fichier(program_path);
    Memory memory(8);
    Register a, b, c, d;
    Register* registers[4] = {&a, &b, &c, &d};
    //Loop interpreting the file with opcodes and operands
    while (std::getline(fichier, ligne)) {
		Instruction instruction(ligne);
        //Case of Opcode and each opcode do operation with the operand
		switch (instruction.opcode){
            case Opcode::SETr:
                *(registers[instruction.operands[0]->parse]) = *(registers[instruction.operands[1]->parse]);
                break;
            case Opcode::SETv:
                *(registers[instruction.operands[0]->parse]) = instruction.operands[1]->parse;
                break;
            case Opcode::ADDv:
                *(registers[instruction.operands[0]->parse]) += instruction.operands[1]->parse;
                break;
            case Opcode::ADDr:
                *(registers[instruction.operands[0]->parse]) += *(registers[instruction.operands[1]->parse]);
                break;
            case Opcode::SUBr:
                *(registers[instruction.operands[0]->parse]) -= *(registers[instruction.operands[1]->parse]);
                break;
            case Opcode::SUBv:
                *(registers[instruction.operands[0]->parse]) -= instruction.operands[1]->parse;
                break;
            case Opcode::PRINT:
                std::cout<<*(registers[instruction.operands[0]->parse])<<std::endl;
                break;
            case Opcode::IFNZ:
                if (*(registers[instruction.operands[0]->parse]) == 0){
                    std::getline(fichier, ligne);
                }
                break;
            case Opcode::PUSH:
                memory.push(*(registers[instruction.operands[0]->parse]));
                break;
            case Opcode::POP:
                (*(registers[instruction.operands[0]->parse])) = memory.pop();
                break;
            case Opcode::STORE:
                memory[(uint8_t)instruction.operands[0]->parse] = *(registers[instruction.operands[1]->parse]);
                break;
            case Opcode::LOAD:
                (*(registers[instruction.operands[1]->parse])) = memory[(uint8_t)instruction.operands[0]->parse];
                break;
        }


	}
}

int main(int argc, char* argv[]) {
    //If the file is not there, an error will appear
    if (argc < 2) {
        std::cout << "Error: You must insert a file" << std::endl;
    }
    exec(argv[1]);
    return 0;
}
