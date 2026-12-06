#include "lexer.hpp"

#include <format>

auto tokenize(std::string_view source) -> std::vector<Token> {

	auto cdigit = [](char c) -> bool { return '0' <= c && c <= '9'; };
	auto clower = [](char c) -> bool { return 'a' <= c && c <= 'z'; };
	auto cupper = [](char c) -> bool { return 'A' <= c && c <= 'Z'; };
	auto cunder = [](char c) -> bool { return c == '_'; };
	auto cid_start = [&](char c) -> bool { return clower(c) || cupper(c) || cunder(c); };
	auto cid = [&](char c) -> bool { return clower(c) || cupper(c) || cunder(c) || cdigit(c); };
	auto cspace = [&](char c) -> bool { return c == ' ' || c == '\n' || c == '\t'; };

	int cursor = 0;
	auto peek = [&](int offset = 0) { return cursor + offset < int(source.size()) ? source[cursor + offset] : EOF; };
	auto step = [&](int offset = 1) { cursor += offset; };
	auto eat = [&] { char result = peek(); step(); return result; };
	auto end = [&] { return cursor == int(source.size()); };

	using Tag = Token::Tag;

	std::vector<Token> result;
	auto send = [&](Tag tag, int byte_offset, std::string text) { result.emplace_back(tag, byte_offset, std::move(text)); };

	while (true) {
		if (end()) break;

		if (cdigit(peek())) {
			int start = cursor;

			std::string s;
			s.push_back(eat());

			while (cdigit(peek())) s.push_back(eat());

			send(Tag::Number, start, std::move(s));
			continue;
		}

		if (cid_start(peek())) {
			int start = cursor;

			std::string s;
			s.push_back(eat());

			while (cid(peek())) s.push_back(eat());

			if (s == "let") send(Tag::KwLet, start, std::move(s));
			else if (s == "fun") send(Tag::KwFun, start, std::move(s));
			else if (s == "for") send(Tag::KwFor, start, std::move(s));
			else if (s == "if") send(Tag::KwIf, start, std::move(s));
			else if (s == "else") send(Tag::KwElse, start, std::move(s));
			else if (s == "return") send(Tag::KwReturn, start, std::move(s));
			else send(Tag::Identifier, start, std::move(s));

			continue;
		}

		if (peek(0) == '=' && peek(1) == '=') { send(Tag::DoubleEquals, cursor, "=="); step(2); continue; }
		if (peek(0) == '=' && peek(1) == '>') { send(Tag::FatArrow, cursor, "=>"); step(2); continue; }
		if (peek(0) == '-' && peek(1) == '>') { send(Tag::Arrow, cursor, "->"); step(2); continue; }

		if (peek() == '+') { send(Tag::Plus, cursor, "+"); step(); continue; }
		if (peek() == '-') { send(Tag::Minus, cursor, "-"); step(); continue; }
		if (peek() == '*') { send(Tag::Star, cursor, "*"); step(); continue; }
		if (peek() == '/') { send(Tag::Slash, cursor, "/"); step(); continue; }
		if (peek() == '(') { send(Tag::LParen, cursor, "("); step(); continue; }
		if (peek() == ')') { send(Tag::RParen, cursor, ")"); step(); continue; }
		if (peek() == '[') { send(Tag::LBracket, cursor, "["); step(); continue; }
		if (peek() == ']') { send(Tag::RBracket, cursor, "]"); step(); continue; }
		if (peek() == '{') { send(Tag::LBrace, cursor, "{"); step(); continue; }
		if (peek() == '}') { send(Tag::RBrace, cursor, "}"); step(); continue; }
		if (peek() == ':') { send(Tag::Colon, cursor, ":"); step(); continue; }
		if (peek() == ';') { send(Tag::Semicolon, cursor, ";"); step(); continue; }
		if (peek() == ',') { send(Tag::Comma, cursor, ","); step(); continue; }
		if (peek() == '=') { send(Tag::Equals, cursor, "="); step(); continue; }

		if (cspace(peek())) { step(); continue; }

		throw std::runtime_error(std::format("unhandled char: '{:c}' ({:d})", peek(), peek()));
	}

	return result;
}
