#include "registers.h"
#include "instruction.h"

class CPU
{
	public:
		CPU() = default;

		void Execute(Instruction instruction, ArithmeticTarget target, uint8_t additional_data = 0);
		uint8_t Add(uint8_t val);

	private:
		Registers r;
};
