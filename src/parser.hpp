#pragma once

#include "ast.hpp"
#include "token.hpp"

#include <vector>

auto parse_expr(std::vector<Token> const& toks) -> Syntax::Expr;
auto parse_stmt(std::vector<Token> const& toks) -> Syntax::Stmt;
