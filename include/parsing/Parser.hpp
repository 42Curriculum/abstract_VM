#pragma once
#include <vector>
#include "structs.hpp"

struct ParseResult {
    std::vector<Instruction> instructions;
};

class Parser {
public:
    static ParseResult parse(std::vector<Instruction> instructions);
};
