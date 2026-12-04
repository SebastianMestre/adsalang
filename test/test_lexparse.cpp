
#include <lexer.hpp>
#include <parser.hpp>
#include <ast_dump.hpp>

#include <iostream>

auto parse_expr(std::string_view source) -> std::string {
	auto toks = tokenize(source);
	auto expr = parse_expr(toks);
	return to_string(expr);
}

auto parse_stmt(std::string_view source) -> std::string {
	auto toks = tokenize(source);
	auto expr = parse_stmt(toks);
	return to_string(expr);
}

TEST(basic_identifier) {
	assert(parse_expr("x") == "(Var x)");
}

TEST(if_else_stmt_basic) {
	assert(parse_stmt("if x {} else {}") == "(IfElse (Var x) (Block) (Block))");
}

TEST(block_stmt_basic) {
	assert(parse_stmt("{}") == "(Block)");
}
