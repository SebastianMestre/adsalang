#pragma once

#include <string>

struct Token {
	enum class Tag {

		// Simple constant tokens
		DoubleEquals,
		Arrow,
		FatArrow,

		Plus, Minus,
		Star, Slash,

		LParen, RParen,
		LBracket, RBracket,
		LBrace, RBrace,

		Semicolon,
		Equals,

		// keywords
		KwLet,
		KwIf,
		KwElse,
		KwFor,

		// Others
		Identifier,
		Number,

		Eof,
	};

	Tag tag;
	int byte_position;
	std::string content;
};
