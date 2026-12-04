#pragma once

#include "ast.hpp"
#include "bytecode.hpp"

auto compile_to_bytecode(Syntax::Block const& prog) -> Bytecode::Program;
