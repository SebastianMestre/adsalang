#pragma once

#include <vector>

#include <cstdint>

namespace Bytecode {

enum class Op : uint8_t {

	Halt,

	ConstInt,

	Add,
	Sub,
	Mul,
	Div,

	Jump,
	JumpZero,
	JumpNonZero,
};

using Program = std::vector<uint8_t>;

} // namespace Bytecode
