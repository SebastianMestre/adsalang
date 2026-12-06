
#include "ast_dump.hpp"
#include "lexer.hpp"
#include "parser.hpp"

#include <fstream>
#include <iostream>
#include <memory>
#include <variant>
#include <vector>

#include <cassert>

int main(int argc, char** argv) {

	if (argc != 2) {
		std::cerr << "usage: " << argv[0] << " <file>\n";
		return 1;
	}

	std::ifstream f(argv[1], std::ios::ate);
	if (!f) {
		std::cerr << "failed to open\n";
		return 1;
	}

	std::string content;
	{
		auto const size = f.tellg();
		content.reserve(size);
		f.seekg(0);
		content.assign(std::istreambuf_iterator(f), std::istreambuf_iterator<char>());
	}

	auto toks = tokenize(content);
	auto e = parse_stmt(toks);
	dump_ast(std::cout, e);
	std::cout << "\n";

}
