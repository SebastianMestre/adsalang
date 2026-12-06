#pragma once

#include "ast.hpp"

#include <iosfwd>
#include <string>

auto dump_ast(std::ostream& out, Syntax::Expr const& expr) -> void;
auto dump_ast(std::ostream& out, Syntax::Stmt const& stmt) -> void;
auto dump_ast(std::ostream& out, Syntax::Type const& type) -> void;

auto to_string(Syntax::Expr const& expr) -> std::string;
auto to_string(Syntax::Stmt const& stmt) -> std::string;
auto to_string(Syntax::Type const& type) -> std::string;
