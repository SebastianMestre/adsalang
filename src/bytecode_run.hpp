#pragma once

#include "bytecode.hpp"
#include "runtime.hpp"

void run_program(Runtime::Machine&, Bytecode::Program const&);
