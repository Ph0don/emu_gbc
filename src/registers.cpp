#include "registers.h"

uint16_t Registers::get_af() const
{
	return static_cast<uint16_t>(a) << 8 | static_cast<uint16_t>(f); 
}

void Registers::set_af(uint16_t val)
{
	a = static_cast<uint8_t>((val & 0xFF00) >> 8);
	f = static_cast<uint8_t>(val & 0xFF);
}


uint16_t Registers::get_bc() const
{
	return static_cast<uint16_t>(b) << 8 | static_cast<uint16_t>(c); 
}

void Registers::set_bc(uint16_t val)
{
	b = static_cast<uint8_t>((val & 0xFF00) >> 8);
	c = static_cast<uint8_t>(val & 0xFF);
}

uint16_t Registers::get_de() const
{
	return static_cast<uint16_t>(d) << 8 | static_cast<uint16_t>(e); 
}

void Registers::set_de(uint16_t val)
{
	d = static_cast<uint8_t>((val & 0xFF00) >> 8);
	e = static_cast<uint8_t>(val & 0xFF);
}

uint16_t Registers::get_hl() const
{
	return static_cast<uint16_t>(h) << 8 | static_cast<uint16_t>(l); 
}

void Registers::set_hl(uint16_t val)
{
	h = static_cast<uint8_t>((val & 0xFF00) >> 8);
	l = static_cast<uint8_t>(val & 0xFF);
}

