#include "parser.hpp"

#include <cassert>

using Tag = Token::Tag;

using namespace Syntax;

struct Operator {
	Token const& tok;
	int lp, rp;
	Binop::Tag tag;
};

struct Parser {

	Parser(std::vector<Token> const& toks_)
		: toks{toks_}
		, cursor{0} {}

	auto stmt() -> Stmt {
		if (eat(Tag::KwIf)) {
			auto cond = expr();
			auto true_case = block();
			auto false_case = eat(Tag::KwElse) ? block() : Block{{}};
			return std::make_unique<IfElse>(
				std::move(cond), std::move(true_case), std::move(false_case));
		} else if (eat(Tag::KwLet)) {
			if (peek() != Tag::Identifier) fail();
			auto const& name_tok = take();
			if (!eat(Tag::Equals)) fail();
			auto value_expr = expr();
			if (!eat(Tag::Semicolon)) fail();
			return std::make_unique<Let>(name_tok.content, std::move(value_expr));
		} else if (eat(Tag::KwReturn)) {
			auto value = expr();
			if (!eat(Tag::Semicolon)) fail();
			return std::make_unique<Return>(std::move(value));
		} else if(peek() == Tag::KwFun) {
			return std::make_unique<FunctionDefinition>(function_definition());
		} else if (peek() == Tag::LBrace) {
			return std::make_unique<Block>(block());
		}
		fail();
	}

	auto block() -> Block {
		if (!eat(Tag::LBrace)) {
			fail();
		}
		auto items = std::vector<Stmt>();
		while (!eat(Tag::RBrace)) {
			items.push_back(stmt());
		}
		return {std::move(items)};
	}

	auto function_definition() -> FunctionDefinition {
		if (!eat(Tag::KwFun)) fail();
		if (peek() != Tag::Identifier) fail();
		auto const& name = take();
		if (!eat(Tag::LParen)) fail();
		auto params = std::vector<TypedBinder>();
		if (!eat(Tag::RParen)) while (true) {
			if (peek() != Tag::Identifier) fail();
			auto const& param_name = take();
			if (!eat(Tag::Colon)) fail();
			auto param_t = type();
			params.emplace_back(param_name.content, std::move(param_t));
			if (eat(Tag::Comma)) continue;
			if (eat(Tag::RParen)) break;
			fail();
		}
		if (!eat(Tag::Colon)) fail();
		auto t = type();
		auto body = block();
		return {name.content, std::move(params), std::move(t), std::move(body)};
	}

	auto type() -> Type {
		if (peek() == Tag::Identifier) {
			return std::make_unique<Var>(take().content);
		}
		fail();
	}

	auto expr() -> Expr {
		return expr_bp(0);
	}

	auto expr_bp(int bp) -> Expr {
		auto lhs = primary_expr();
		while (true) {
			auto op = maybe_op();
			if (!op) break;
			if (op->lp < bp) break;
			step();

			if (op->tok.tag == Tag::LParen) {
				lhs = std::make_unique<Call>(call_cont(std::move(lhs)));
			} else {
				auto rhs = expr_bp(op->rp);
				lhs = std::make_unique<Binop>(
					op->tag, std::move(lhs), std::move(rhs));
			}
		}
		return lhs;
	}

	auto call_cont(Expr lhs) -> Call {
		std::vector<Expr> args;
		if (!eat(Tag::RParen)) while (true) {
			auto arg = expr();
			args.push_back(std::move(arg));
			if (eat(Tag::Comma)) continue;
			if (eat(Tag::RParen)) break;
			fail();
		}
		return {std::move(lhs), std::move(args)};
	}

	auto maybe_op() -> std::optional<Operator> {
		if (peek() == Tag::DoubleEquals) return Operator{get(), 1, 2, Binop::Tag::CmpEqual};
		if (peek() == Tag::Plus) return Operator{get(), 3, 4, Binop::Tag::Add};
		if (peek() == Tag::Minus) return Operator{get(), 3, 4, Binop::Tag::Sub};
		if (peek() == Tag::Star) return Operator{get(), 5, 6, Binop::Tag::Mul};
		if (peek() == Tag::Slash) return Operator{get(), 5, 6, Binop::Tag::Div};
		if (peek() == Tag::LParen) return Operator{get(), 7, 8, Binop::Tag::Add}; // postfix operator doesn't need rp but putting an 8 for consistency
		return std::nullopt;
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
		std::string message;
		message += "Error: failed to parse\n";
		if (peek() != Tag::Eof) {
			message += "       current token: '";
			message += get().content;
			message += "'\n";
		}

		throw std::runtime_error(std::move(message));
	}

	auto take() -> Token const& {
		auto const& result = get();
		step();
		return result;
	}

	auto peek() -> Tag {
		return cursor < int(toks.size()) ? toks[cursor].tag : Tag::Eof;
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
	return Parser{toks}.expr();
};

auto parse_stmt(std::vector<Token> const& toks) -> Stmt {
	return Parser{toks}.stmt();
};
