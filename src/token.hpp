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

		// keywords
		KwLet,
		KwIf,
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
