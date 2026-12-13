#pragma once
#include <vector>
#include "structs.hpp"
#include "operand/IOperand.hpp"
#include "parsing/Parser.hpp"

class VM {
    std::vector<IOperand const *> _stack;

    void _push(IOperand const *operand);
    IOperand const *_pop(int line);
    IOperand const *_top(int line) const;

    void _exec_push(Instruction const &instr);
    void _exec_pop(Instruction const &instr);
    void _exec_dump();
    void _exec_assert(Instruction const &instr);
    void _exec_arith(Instruction const &instr);
    void _exec_print(Instruction const &instr);

public:
    VM();
    ~VM();

    void executeFile(ParseResult const &result);
    bool executeOne(Instruction const &instr);
};
