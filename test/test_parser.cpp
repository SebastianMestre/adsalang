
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
