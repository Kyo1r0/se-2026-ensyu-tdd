#!/bin/sh

name=$1
cat SegTree.cpp  >  submit-${name}.cpp
cat Solver.cpp   >> submit-${name}.cpp
echo "" >> submit-${name}.cpp
echo "int main() { Solve${name}(std::cin, std::cout); return 0; }" >> submit-${name}.cpp