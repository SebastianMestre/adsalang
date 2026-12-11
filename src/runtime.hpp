#pragma once

#include <variant>
#include <vector>

namespace Runtime {

using Int = int64_t;
using Value = std::variant<Int>;

struct Machine {
	auto pop() -> void;

	auto push_int(Int x) -> void;
	auto peek_int() -> Int&;

private:
	std::vector<Value> tmp_stack;
};

} // namespace Runtime
