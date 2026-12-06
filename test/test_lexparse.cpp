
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

TEST(block_stmt_basic) {
	assert(parse_stmt("{}") == "(Block)");
}

TEST(block_stmt_nested) {
	assert(parse_stmt("{{}}") == "(Block (Block))");
	assert(parse_stmt("{{}{}}") == "(Block (Block) (Block))");
}

TEST(if_stmt_basic) {
	assert(parse_stmt("if x {}") == "(IfElse (Var x) (Block) (Block))");
}

TEST(if_stmt_else) {
	assert(parse_stmt("if x {{}} else {{}}") == "(IfElse (Var x) (Block (Block)) (Block (Block)))");
}

TEST(let_stmt) {
	assert(parse_stmt("let x = 10;") == "(Let x (Number 10))");
	assert(parse_stmt("let x = y + z;") == "(Let x (Binop Add (Var y) (Var z)))");
}

TEST(function_definitions) {
	assert(parse_stmt("fun f(): b { }") == "(FunctionDefinition f () (Var b) (Block))");
	assert(parse_stmt("fun f(x: a): b { }") == "(FunctionDefinition f ((x (Var a))) (Var b) (Block))");
	assert(parse_stmt("fun f(x: a, y: t): b { }") == "(FunctionDefinition f ((x (Var a)) (y (Var t))) (Var b) (Block))");
}

TEST(call_expression) {
	assert(parse_expr("f()") == "(Call (Var f) ())");
	assert(parse_expr("f(x)") == "(Call (Var f) ((Var x)))");
	assert(parse_expr("f(x,y)") == "(Call (Var f) ((Var x) (Var y)))");
	assert(parse_expr("1+f()") == "(Binop Add (Number 1) (Call (Var f) ()))");
	assert(parse_expr("f()+1") == "(Binop Add (Call (Var f) ()) (Number 1))");
}

TEST(return_stmt) {
	assert(parse_stmt("return x;") == "(Return (Var x))");
}

TEST(misc_example) {
	// just checking parsing succeeds
	parse_stmt(R"(
fun pow(x: int, n: int): int {
	if n == 0 {
		return 1;
	}
	return x * pow(x, n-1);
}
	)");
}
