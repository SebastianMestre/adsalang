#pragma once

#include <memory>
#include <string>
#include <variant>

namespace Syntax {

struct Var;
struct Number;
struct Binop;

using Expr = std::variant<
	std::unique_ptr<Var>, std::unique_ptr<Number>, std::unique_ptr<Binop>>;

struct Var {
	std::string name;

	Var(std::string name_)
		: name{std::move(name_)} {}
};

struct Number {
	int64_t value;

	Number(int value_)
		: value{value_} {}
};

struct Binop {
	enum class Tag {
		Add,
		Sub,
		Mul,
		Div,
	};

	Tag tag;
	Expr lhs;
	Expr rhs;

	Binop(Tag tag_, Expr lhs_, Expr rhs_)
		: tag{tag_}
		, lhs{std::move(lhs_)}
		, rhs{std::move(rhs_)} {}
};

} // namespace Syntax
