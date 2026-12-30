#include <cstdint>

constexpr uint8_t ZERO_FLAG_BYTE_POS = 7; 
constexpr uint8_t SUBTRACT_FLAG_BYTE_POS = 6; 
constexpr uint8_t HALF_CARRY_FLAG_BYTE_POS = 5; 
constexpr uint8_t CARRY_FLAG_BYTE_POS = 4; 

struct FlagsRegister
{
	bool zero;
	bool subtract;
	bool half_carry;
	bool carry;
	
	FlagsRegister() : zero(false),subtract(false),half_carry(false),carry(false) {}
	FlagsRegister(uint8_t val) 
	{
		zero = val >> ZERO_FLAG_BYTE_POS & 0b1;
		subtract = val >> SUBTRACT_FLAG_BYTE_POS & 0b1;
		half_carry = val >> HALF_CARRY_FLAG_BYTE_POS & 0b1;
		carry = val >> CARRY_FLAG_BYTE_POS & 0b1;
	}

	operator uint8_t() const 
	{ 
		return static_cast<uint8_t>(zero) << ZERO_FLAG_BYTE_POS | static_cast<uint8_t>(subtract) << SUBTRACT_FLAG_BYTE_POS | 
			static_cast<uint8_t>(half_carry) << HALF_CARRY_FLAG_BYTE_POS | static_cast<uint8_t>(carry) << CARRY_FLAG_BYTE_POS;
	}

};

struct Registers
{
	uint8_t a;
	uint8_t b;
	uint8_t c;
	uint8_t d;
	uint8_t e;
	FlagsRegister f;
	uint8_t h;
	uint8_t l;

	uint16_t get_af() const;
	void set_af(uint16_t val);

	uint16_t get_bc() const;
	void set_bc(uint16_t val);
	

	uint16_t get_de() const;
	void set_de(uint16_t val);

	uint16_t get_hl() const;
	void set_hl(uint16_t val);
};
