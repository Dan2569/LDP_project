#ifndef REGISTER_HPP
#define REGISTER_HPP

#include <cstdint>

class Register{
private:
	uint16_t _register= 0;

public: // For the first three operator of the function, an edge case has been considered base on the size of register
	//Set the register with the value or define with an other register
	constexpr void operator=(uint16_t value) {
		this->_register = value;
	}
	//Do the addition between the register and the value 
	constexpr void operator+=(uint16_t value){
		if ((int)this->_register + (int)value > 65535) {
			this->_register = 65535;
		} else {
			this->_register = this->_register + value;
		}
	}
	//Do the substraction between the register and the value
	constexpr void operator-=(uint16_t value){
		if ((int)this->_register - (int)value < 0) {
			this->_register = 0;
		} else {
			this->_register = this->_register - value;
		}
	}
	//Reading for the assignation
	//int a = (_register)
	operator uint16_t() const { return _register;};
};

#endif