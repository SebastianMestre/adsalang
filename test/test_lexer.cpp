
#include <token.hpp>
#include <lexer.hpp>

using Tag = Token::Tag;

TEST(empty_string_returns_no_tokens) {
	auto toks = tokenize("");
	assert(toks.empty());
}

TEST(basic_identifier) {
	auto toks = tokenize("hello_world");
	assert(toks.size() == 1);
	assert(toks[0].tag == Tag::Identifier);
	assert(toks[0].content == "hello_world");
}

TEST(basic_number) {
	auto toks = tokenize("42");
	assert(toks.size() == 1);
	assert(toks[0].tag == Tag::Number);
	assert(toks[0].content == "42");
}

TEST(split_by_space) {
	auto toks = tokenize("id1 id2");
	assert(toks.size() == 2);
}
