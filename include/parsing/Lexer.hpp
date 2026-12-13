#pragma once
#include <vector>
#include <string>
#include <istream>
#include "structs.hpp"

class Lexer {
public:
    static std::vector<Instruction> tokenize(std::istream &input, bool is_stdin);
    static Instruction              tokenizeLine(std::string const &line, int line_num);
};
