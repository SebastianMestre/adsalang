
#include "token.hpp"
#include "parser.hpp"

#include <memory>
#include <variant>
#include <vector>

#include <cassert>

int main() {

	auto toks = std::vector<Token>{};
	toks.emplace_back(Token::Tag::Number, 0, "10");

	auto e = parse_expr(toks);

	assert(std::holds_alternative<std::unique_ptr<Syntax::Number>>(e));
	assert(std::get<std::unique_ptr<Syntax::Number>>(e)->value == 10);
}
