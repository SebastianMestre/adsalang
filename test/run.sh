#!/bin/bash

test_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &> /dev/null && pwd)"

cd $test_dir

CXX=${CXX:-clang++}

if [[ main.cpp -nt main ]]; then
	echo "Compiling test runner"
	$CXX -std=c++20 main.cpp -o main -Wall -Wextra -rdynamic || { echo "failed"; exit 1; }
	echo "done"
fi

./main
