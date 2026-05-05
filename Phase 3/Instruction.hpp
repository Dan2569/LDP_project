#ifndef INSTRUCTION_HPP
#define INSTRUCTION_HPP

#include <string>
#include <cstdint>

//All instruction declare with a enum class
enum class Opcode {
	SETr,
	ADDr,
	SUBr,
	SETv,
	ADDv,
	SUBv,
	PRINT,
	IFNZ,
	PUSH,
	POP,
	LOAD,
	STORE
};

//The two types of an operand with a enum class
enum class OperandType{
	NUMERIC,
	REGISTER,
};

//The value and the types of an operand with a struct
struct Operand {
	OperandType type;
	uint16_t parse;
};


//Main struct who contains all the enum class and struct in order to idenify the ligne
struct Instruction {
	const Opcode opcode;
	const Operand* operands[2];
	Instruction(const std::string& raw);
	//Destructeur: release the memory
	inline ~Instruction() {
		delete operands[0];  
		delete operands[1];
	}
};


#endif