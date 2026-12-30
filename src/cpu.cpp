#include "cpu.h"

void CPU::Execute(Instruction instruction, ArithmeticTarget target, uint8_t additional_data)
{
	switch(instruction):
	{
		case Instruction::ADD:
			uint8_t value = LoadReg8Bit(target);
			auto new_val = Add(value);
			r.a = new_val;
			break;
		case Instruction::ADDHL:
			uint16_t value = 0;
			switch(target):
			{
			case ArithmeticTarget::BC:
				value = r.get_bc();
				break;
			case ArithmeticTarget::DE:
				value = r.get_de();
				break;
			case ArithmeticTarget::HL:
				value = r.get_hl();
				break;
			case ArithmeticTarget::SP:
				//get stack pointer
				break;
			}
			auto new_val = AddHL(value);
			r.set_hl(new_val);
			break;
		case Instruction::ADC:
			uint8_t value = LoadReg8Bit(target);
			auto new_val = ADC(value);
			r.a = new_val;
			break;
		case Instruction::SUB:
			uint8_t value = LoadReg8Bit(target);
			auto new_val = SUB(value);
			r.a = new_val;
			break;
		case Instruction::SBC:
			uint8_t value = LoadReg8Bit(target);
			auto new_val = SBC(value);
			r.a = new_val;
			break;
		case Instruction::AND:
			uint8_t value = LoadReg8Bit(target);
			auto new_val = AND(value);
			r.a = new_val;
			break;
		case Instruction::OR:
			uint8_t value = LoadReg8Bit(target);
			auto new_val = OR(value);
			r.a = new_val;
			break;
		case Instruction::XOR:
			uint8_t value = LoadReg8Bit(target);
			auto new_val = XOR(value);
			r.a = new_val;
			break;
		case Instruction::CP:
			uint8_t value = LoadReg8Bit(target);
			//CP same as sub, but do not store val
			//flags contain comparison info
			SUB(value);
			break;
		case Instruction::INC:
			uint8_t& value = LoadReg8Bit(target);
			r.f.zero = value + 1 == 0;
			r.f.subtract = false;
			r.f.half_carry = (value & 0x0F) + 1 > 0x0F;
			value += 1;
			break;
		case Instruction::DEC:
			uint8_t& value = LoadReg8Bit(target);
			r.f.zero = value - 1 == 0;
			r.f.subtract = true;
			r.f.half_carry = (value & 0x0F) < (0x01);
			value -= 1;
			break;
		case Instruction::CCF:
			r.f.carry = !r.f.carry;
			r.f.subtract = false;
			r.f.half_carry = false;
			break;
		case Instruction::SCF:
			r.f.carry = true;
			r.f.subtract = false;
			r.f.half_carry = false;
			break;
		case Instruction::RRA:
			//copy carry flag as byte and replace flag with a's rightmost bit 
			uint8_t carry = static_cast<uint8_t>(r.f.carry);
			r.f.carry = static_cast<bool>(r.a & 0x01);
			//shift right, dropping bit 0, and replace bit 7 with previous carry bit
			r.a = r.a >> 1;
			r.a |= carry << 7;

			r.f.subtract = false;
			r.f.half_carry = false;
			r.f.zero = r.a == 0;
			break;
		case Instruction::RLA:
			//copy carry flag as byte and replace flag with a's leftmost bit 
			uint8_t carry = static_cast<uint8_t>(r.f.carry);
			r.f.carry = static_cast<bool>(r.a & (0x01 << 7));
			//shift left, dropping bit 7, and replace bit 0 with previous carry bit
			r.a = r.a << 1;
			r.a |= carry;

			r.f.subtract = false;
			r.f.half_carry = false;
			r.f.zero = r.a == 0;
			break;
		case Instruction::RRCA:
			auto zero_bit = r.a & 0x01;
			r.f.carry = static_cast<bool>(zero_bit);
			r.a = r.a >> 1;
			r.a |= zero_bit << 7;

			r.f.zero = r.a == 0;
			r.f.subtract = false;
			r.f.half_carry = false;
			break;
		case Instruction::RLCA:
			auto seven_bit = r.a >> 7;
			r.f.carry = static_cast<bool>(seven_bit);
			r.a = r.a << 1;
			r.a |= seven_bit;

			r.f.zero = r.a == 0;
			r.f.subtract = false;
			r.f.half_carry = false;
			break;
		case Instruction::CPL:
			r.a = ~r.a;
			r.f.subtract = true;
			r.f.half_carry = true;
			break;

		case Instruction::BIT:
			auto register = LoadReg8Bit(target);
			r.f.zero = ((register >> additional_data) & 0x01)  == 0;
			r.f.subtract = false;
			r.f.half_carry = true;
			break;

	}
}

uint8_t& CPU::LoadReg8Bit(ArithmeticTarget target)
{
	switch(target):
	{
	case ArithmeticTarget::A:
		return r.a;
	case ArithmeticTarget::B:
		return r.b;
	case ArithmeticTarget::C:
		return r.c;
	case ArithmeticTarget::D:
		return r.d;
	case ArithmeticTarget::E:
		return r.e;
	case ArithmeticTarget::H:
		return r.h;
	case ArithmeticTarget::L:
		return r.l;			
	}
}

uint8_t CPU::Add(uint8_t val)
{
	uint8_t new_val = r.a + val;

	bool did_overflow = new_val < r.a;

	r.f.zero = new_val == 0;
	r.f.subtract = false;
	r.f.carry = did_overflow;
	r.f.half_carry = (r.a & 0xF) + (val & 0xF) > 0xF;

	return new_val;
}

uint16_t CPU::AddHL(uint16_t val)
{
	uint16_t new_val = r.get_hl() + val;
	bool did_overflow = new_val < r.get_hl();

	r.f.subtract = false;
	r.f.carry = did_overflow;
	r.f.half_carry = (r.get_hl() & 0x0FFF) + (val & 0x0FFF) > 0x0FFF;
	return new_val;
}

uint8_t CPU::ADC(uint8_t val)
{
	uint8_t new_val = r.a + val;

	bool did_overflow = new_val < r.a ? true : new_val + r.f.carry < new_val;
	new_val += r.f.carry;

	r.f.zero = new_val == 0;
	r.f.subtract = false;
	r.f.carry = did_overflow;
	r.f.half_carry = (r.a & 0xF) + (val & 0xF) + (static_cast<uint8_t>(r.f.carry) & 0xF) > 0xF;

	return new_val;
}

uint8_t CPU::SUB(uint8_t val)
{
	uint8_t new_val = r.a - val;
	bool did_underflow = new_val > r.a;
	r.f.zero = new_val == 0;
	r.f.subtract = true;
	r.f.carry = did_underflow;
	r.f.half_carry = (r.a & 0x0F) < (val & 0x0F);
	return new_val;
}

uint8_t CPU::SBC(uint8_t val)
{
	uint8_t new_val = r.a - val;
	bool did_underflow = new_val > r.a ? true : new_val - r.f.carry > new_val;
	new_val -= r.f.carry;
	r.f.zero = new_val == 0;
	r.f.subtract = true;
	r.f.carry = did_underflow;
	r.f.half_carry = ((r.a & 0x0F) - (val & 0x0F) - static_cast<int>(r.f.carry)) < 0; 
	return new_val;
}

uint8_t CPU::AND(uint8_t val)
{
	uint8_t new_val = r.a & val;
	r.f.zero = new_val == 0;
	r.f.subtract = false;
	r.f.half_carry = true;
	r.f.carry = false;
	return new_val;
}

uint8_t CPU::OR(uint8_t val)
{
	uint8_t new_val = r.a | val;
	r.f.zero = new_val == 0;
	r.f.subtract = false;
	r.f.half_carry = false;
	r.f.carry = false;
	return new_val;
}

uint8_t CPU::XOR(uint8_t val)
{
	uint8_t new_val = r.a ^ val;
	r.f.zero = new_val == 0;
	r.f.subtract = false;
	r.f.half_carry = false;
	r.f.carry = false;
	return new_val;
}

