#pragma once

#include "token.hpp"

#include <vector>
#include <string_view>

auto tokenize(std::string_view source) -> std::vector<Token>;
