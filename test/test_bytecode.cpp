#include <runtime.hpp>
#include <bytecode.hpp>
#include <bytecode_run.hpp>

TEST(push_int) {
	Runtime::Machine m;
	m.push_int(1337);
	assert(m.peek_int() == 1337);
}

TEST(push_int_in_bytecode) {
	Runtime::Machine m;
	Bytecode::Program p(10);
	p[0] = uint8_t(Bytecode::Op::ConstInt);
	int64_t x = 1337;
	memcpy(&p[1], &x, sizeof(x));
	p[9] = uint8_t(Bytecode::Op::Halt);
	run_program(m, p);
	assert(m.peek_int() == 1337);
}
