#pragma once
#include <string>

enum eInstructionType {
    PUSH,
    POP,
    DUMP,
    ASSERT,
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    PRINT,
    EXIT,
    INSTRUCTION_TYPE_COUNT
};

enum eOperandType {
    Int8 = 0,
    Int16,
    Int32,
    Float,
    Double,
    OPERAND_TYPE_COUNT
};

static constexpr char const *OPERAND_TYPE_NAMES[5] = {
    "int8", "int16", "int32", "float", "double"
};

struct Instruction {
    eInstructionType type;
    bool             hasOperand;
    eOperandType     operandType;
    std::string      operandVal;
    int              line;
};
