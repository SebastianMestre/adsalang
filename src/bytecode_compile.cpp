#include "bytecode_compile.hpp"

using Op = Bytecode::Op;

enum class PatchTarget : uint32_t {};

struct Compiler {
	std::vector<uint8_t> program;

	void compile(Syntax::Var const& expr) {
		// TODO
		const_int(0);
	}

	void compile(Syntax::Number const& expr) {
		const_int(expr.value);
	}

	void compile(Syntax::Binop const& expr) {
		using Tag = Syntax::Binop::Tag;
		compile(expr.lhs);
		compile(expr.rhs);
		if (expr.tag == Tag::Add) op(Op::Add);
		else if (expr.tag == Tag::Sub) op(Op::Sub);
		else if (expr.tag == Tag::Mul) op(Op::Mul);
		else if (expr.tag == Tag::Div) op(Op::Div);
	}

	void compile(Syntax::Call const& expr) {
		// TODO
		const_int(0);
	}

	void compile(Syntax::IfElse const& stmt) {
		compile(stmt.cond);
		auto p1 = jump_zero();
		compile(stmt.true_case);
		auto p2 = jump();
		patch(p1, current_pc());
		compile(stmt.false_case);
		patch(p2, current_pc());
	}

	void compile(Syntax::Let const& stmt) {
		// TODO
	}

	void compile(Syntax::Block const& stmt) {
		for (auto const& item : stmt.body) {
			compile(item);
		}
	}

	void compile(Syntax::FunctionDefinition const& stmt) {
		// TODO
	}

	void compile(Syntax::Return const& stmt) {
		// TODO
	}

	void compile(Syntax::Expr const& expr) {
		std::visit([&](auto const& expr_) {
			compile(*expr_);
		}, expr);
	}

	void compile(Syntax::Stmt const& stmt) {
		std::visit([&](auto const& stmt_) {
			compile(*stmt_);
		}, stmt);
	}



private:

	auto const_int(int64_t x) -> void {
		op(Op::ConstInt);
		imm_int(x);
	}

	auto current_pc() -> PatchTarget {
		return PatchTarget(int32_t(program.size()));
	}

	auto jump() -> PatchTarget {
		op(Op::Jump);
		auto pt = current_pc();
		imm_int(-1);
		return pt;
	}

	auto jump_zero() -> PatchTarget {
		op(Op::JumpZero);
		auto pt = current_pc();
		imm_int(-1);
		return pt;
	}

	auto patch(PatchTarget patch_location, PatchTarget jump_target) -> void {
		memcpy(&program[int32_t(patch_location)], &jump_target, sizeof(jump_target));
	}

	auto literal_byte(uint8_t x) -> void {
		program.push_back(x);
	}

	auto imm_int(int64_t x) -> void {
		uint8_t data[sizeof(x)];
		memcpy(data, &x, sizeof(x));
		for (uint8_t y : data) {
			literal_byte(y);
		}
	}

	auto op(Op x) -> void {
		literal_byte(uint8_t(x));
	}
};

auto compile_to_bytecode(Syntax::Block const& prog) -> Bytecode::Program {
	auto c = Compiler{};
	c.compile(prog);
	return std::move(c.program);
}
