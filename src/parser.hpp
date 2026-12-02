#pragma once

#include "ast.hpp"
#include "token.hpp"

#include <vector>

auto parse_expr(std::vector<Token> const& toks) -> Syntax::Expr;
