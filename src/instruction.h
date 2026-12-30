
enum class Instruction
{
	ADD,
	ADDHL,
	ADC,
	SUB,
	SBC,
	AND,
	OR,
	XOR,
	CP,
	INC,
	DEC,
	CCF,
	SCF,
	RRA,
	RLA,
	RRCA,
	RLCA,
	CPL,
	BIT,
	RESET,
	SET,
	SRL,
	RR,
	RL,
	RRC,
	RLC,
	SRA,
	SLA,
	SWAP
};

enum class ArithmeticTarget
{
	A, B, C, D, E, H, L,
	BC, DE, HL, SP
};
