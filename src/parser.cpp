#include "parser.hpp"

#include <cassert>

using Tag = Token::Tag;

using namespace Syntax;

struct Parser {

	Parser(std::vector<Token> const& toks_):toks{toks_}, cursor{0} {}

	auto expr() -> Expr {
		return expr_bp(0);
	}

	auto expr_bp(int bp) -> Expr {
		auto lhs = primary_expr();
		// TODO: parse operators and precedence
		return lhs;
	}

	auto primary_expr() -> Expr {
		if (peek() == Tag::Identifier) {
			auto const& tok = take();
			return std::make_unique<Var>(tok.content);
		} else if (peek() == Tag::Number) {
			auto const& tok = take();
			return std::make_unique<Number>(std::stoll(tok.content));
		} else {
			fail();
		}
	}

private:
	[[noreturn]] auto fail() -> void {
		throw std::runtime_error("failed to parse");
	}

	auto take() -> Token const& { 
		auto const& result = get();
		step();
		return result;
	}

	auto peek() -> Tag {
		return cursor < int(toks.size()) ? toks[cursor].tag : Tag::Eof ;
	}

	auto get() -> Token const& { 
		assert(cursor < int(toks.size()));
		return toks[cursor];
	}

	auto step() -> void {
		cursor += 1;
	}

	auto eat(Tag tag) -> bool {
		if (peek() == tag) {
			step();
			return true;
		} else {
			return false;
		}
	}

private:
	std::vector<Token> const& toks;
	int cursor;
};

auto parse_expr(std::vector<Token> const& toks) -> Expr {
	auto parser = Parser{toks};
	return parser.expr();
};
