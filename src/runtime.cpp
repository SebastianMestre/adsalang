#include "runtime.hpp"

namespace Runtime {

auto Machine::pop() -> void {
	tmp_stack.pop_back();
}

auto Machine::push_int(Int x) -> void {
	tmp_stack.emplace_back(x);
}

auto Machine::peek_int() -> Int& {
	return std::get<Int>(tmp_stack.back());
}

} // namespace Runtime
