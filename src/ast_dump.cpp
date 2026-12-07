#include "ast_dump.hpp"

#include <sstream>

auto to_string(Syntax::Expr const& expr) -> std::string {
	std::stringstream ss;
	dump_ast(ss, expr);
	return std::move(ss).str();
}

auto to_string(Syntax::Stmt const& stmt) -> std::string {
	std::stringstream ss;
	dump_ast(ss, stmt);
	return std::move(ss).str();
}

auto dump_ast(std::ostream& out, Syntax::Var const& expr) -> void {
	out << "(Var " << expr.name << ")";
}

auto dump_ast(std::ostream& out, Syntax::Number const& expr) -> void {
	out << "(Number " << expr.value << ")";
}

auto dump_ast(std::ostream& out, Syntax::Binop const& expr) -> void {
	char const* strings[] = {
		"Add", "Sub", "Mul", "Div", "CmpEqual",
	};
	out << "(Binop " << strings[int(expr.tag)] << " ";
	dump_ast(out, expr.lhs);
	out << " ";
	dump_ast(out, expr.rhs);
	out << ")";
}

auto dump_ast(std::ostream& out, Syntax::Call const& expr) -> void {
	out << "(Call";
	out << " ";
	dump_ast(out, expr.target);
	out << " ";
	out << "(";
	auto sep = "";
	for (auto const& arg : expr.args) {
		out << sep;
		sep = " ";
		dump_ast(out, arg);
	}
	out << ")";
	out << ")";
}

auto dump_ast(std::ostream& out, Syntax::Expr const& expr) -> void {
	std::visit([&](auto const& expr_) {
		dump_ast(out, *expr_);
	}, expr);
}

auto dump_ast(std::ostream& out, Syntax::Block const& stmt) -> void {
	out << "(Block";
	for (auto const& item : stmt.body) {
		out << " ";
		dump_ast(out, item);
	}
	out << ")";
}

auto dump_ast(std::ostream& out, Syntax::IfElse const& stmt) -> void {
	out << "(IfElse";
	out << " ";
	dump_ast(out, stmt.cond);
	out << " ";
	dump_ast(out, stmt.true_case);
	out << " ";
	dump_ast(out, stmt.false_case);
	out << ")";
}

auto dump_ast(std::ostream& out, Syntax::Let const& stmt) -> void {
	out << "(Let " << stmt.name << " ";
	dump_ast(out, stmt.expr);
	out << ")";
}

auto dump_ast(std::ostream& out, Syntax::FunctionDefinition const& stmt) -> void {
	out << "(FunctionDefinition " << stmt.name;
	out << " ";
	out << "(";
	auto sep = "";
	for (auto const& binder : stmt.params) {
		out << sep;
		sep = " ";
		out << "(";
		out << binder.name;
		out << " ";
		dump_ast(out, binder.type);
		out << ")";
	}
	out << ")";
	out << " ";
	dump_ast(out, stmt.return_type);
	out << " ";
	dump_ast(out, stmt.body);
	out << ")";
}

auto dump_ast(std::ostream& out, Syntax::Return const& stmt) -> void {
	out << "(Return";
	out << " ";
	dump_ast(out, stmt.value);
	out << ")";
}

auto dump_ast(std::ostream& out, Syntax::Stmt const& stmt) -> void {
	std::visit([&](auto const& stmt_) {
		dump_ast(out, *stmt_);
	}, stmt);
}

auto dump_ast(std::ostream& out, Syntax::Type const& type) -> void {
	std::visit([&](auto const& type_) {
		dump_ast(out, *type_);
	}, type);
}

