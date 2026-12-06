#pragma once

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace Syntax {

struct Var;

struct Number;
struct Binop;
struct Call;

struct Block;
struct IfElse;
struct Let;
struct FunctionDefinition;
struct Return;

using Expr = std::variant<
	std::unique_ptr<Var>, std::unique_ptr<Number>, std::unique_ptr<Binop>,
	std::unique_ptr<Call>>;

using Stmt = std::variant<
	std::unique_ptr<Block>, std::unique_ptr<IfElse>, std::unique_ptr<Let>,
	std::unique_ptr<FunctionDefinition>, std::unique_ptr<Return>>;

using Type = std::variant<std::unique_ptr<Var>>;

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
		CmpEqual,
	};

	Tag tag;
	Expr lhs;
	Expr rhs;

	Binop(Tag tag_, Expr lhs_, Expr rhs_)
		: tag{tag_}
		, lhs{std::move(lhs_)}
		, rhs{std::move(rhs_)} {}
};

struct Call {
	Expr target;
	std::vector<Expr> args;

	Call(Expr target_, std::vector<Expr> args_)
		: target{std::move(target_)}
		, args{std::move(args_)} {}
};

struct Block {
	std::vector<Stmt> body;

	Block(std::vector<Stmt> body_)
		: body{std::move(body_)} {}
};

struct IfElse {
	Expr cond;
	Block true_case;
	Block false_case;

	IfElse(Expr cond_, Block true_case_, Block false_case_)
		: cond{std::move(cond_)}
		, true_case{std::move(true_case_)}
		, false_case{std::move(false_case_)} {}
};

struct Let {
	std::string name;
	Expr expr;

	Let(std::string name_, Expr expr_)
		: name{std::move(name_)}
		, expr{std::move(expr_)} {}
};

struct TypedBinder {
	std::string name;
	Type type;
};

struct FunctionDefinition {
	std::string name;
	std::vector<TypedBinder> params;
	Type return_type;
	Block body;

	FunctionDefinition(
		std::string name_, std::vector<TypedBinder> params_, Type return_type_,
		Block body_)
		: name{std::move(name_)}
		, params{std::move(params_)}
		, return_type{std::move(return_type_)}
		, body{std::move(body_)} {}
};

struct Return {
	Expr value;

	Return(Expr value_)
		: value{std::move(value_)} {}
};

} // namespace Syntax
