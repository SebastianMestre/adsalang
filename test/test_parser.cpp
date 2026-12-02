
#include <ast.hpp>
#include <parser.hpp>

using Tag = Token::Tag;
using namespace Syntax;

TEST(number_parses_as_number) {
	auto toks = std::vector<Token>();
	toks.push_back({ Tag::Number, 0, "10" });
	auto e = parse_expr(toks);
	assert(std::holds_alternative<std::unique_ptr<Number>>(e));
	assert(std::get<std::unique_ptr<Number>>(e)->value == 10);
}

TEST(variable_parses_as_variable) {
	auto toks = std::vector<Token>();
	toks.push_back({ Tag::Identifier, 0, "xyz" });
	auto e = parse_expr(toks);
	assert(std::holds_alternative<std::unique_ptr<Var>>(e));
	assert(std::get<std::unique_ptr<Var>>(e)->name == "xyz");
}

TEST(basic_binop) {
	auto toks = std::vector<Token>();
	toks.push_back({ Tag::Identifier, 0, "x" });
	toks.push_back({ Tag::Plus, 1, "+" });
	toks.push_back({ Tag::Number, 0, "1" });
	auto e = parse_expr(toks);
	assert(std::holds_alternative<std::unique_ptr<Binop>>(e));
	assert(std::get<std::unique_ptr<Binop>>(e)->tag == Binop::Tag::Add);
}

TEST(binop_precedence1) {
	auto toks = std::vector<Token>();
	toks.push_back({ Tag::Number, 0, "1" });
	toks.push_back({ Tag::Plus, 1, "+" });
	toks.push_back({ Tag::Number, 0, "1" });
	toks.push_back({ Tag::Star, 1, "*" });
	toks.push_back({ Tag::Number, 0, "1" });
	auto e = parse_expr(toks);
	assert(std::holds_alternative<std::unique_ptr<Binop>>(e));
	auto& e_ = std::get<std::unique_ptr<Binop>>(e);
	assert(e_->tag == Binop::Tag::Add);
	assert(std::holds_alternative<std::unique_ptr<Binop>>(e_->rhs));
}

TEST(binop_precedence2) {
	auto toks = std::vector<Token>();
	toks.push_back({ Tag::Number, 0, "1" });
	toks.push_back({ Tag::Star, 1, "*" });
	toks.push_back({ Tag::Number, 0, "1" });
	toks.push_back({ Tag::Plus, 1, "+" });
	toks.push_back({ Tag::Number, 0, "1" });
	auto e = parse_expr(toks);
	assert(std::holds_alternative<std::unique_ptr<Binop>>(e));
	auto& e_ = std::get<std::unique_ptr<Binop>>(e);
	assert(e_->tag == Binop::Tag::Add);
	assert(std::holds_alternative<std::unique_ptr<Binop>>(e_->lhs));
}
