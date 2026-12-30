#include <print>
#include "registers.h"

int main(int argc, char** argv)
{

	Registers r;
	r.a = 0xFF;
	r.f.zero = true;
	r.f.carry = true;
	std::println("{:#b}",r.get_af());
	return 0;
}
