#include "bytecode_run.hpp"

#include <cstring>

auto run_program(Runtime::Machine& m, Bytecode::Program const& p) -> void {
	using Bytecode::Op;

	auto cursor = 0;

	auto decode_op = [&] {
		auto byte = p[cursor];
		cursor++;
		return Bytecode::Op(byte);
	};

	auto decode_imm_int = [&] {
		auto result = int64_t{};
		memcpy(&result, &p[cursor], sizeof(result));
		cursor += sizeof(result);
		return result;
	};

	while (true) switch (decode_op()) {
		case Op::Halt: return;
		case Op::ConstInt: {
			auto x = decode_imm_int();
			m.push_int(x);
		} break;
	}

}
