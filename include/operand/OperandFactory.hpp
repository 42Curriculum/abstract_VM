#pragma once
#include <string>
#include <cstdint>
#include "operand/IOperand.hpp"
#include "structs.hpp"

class OperandFactory {
    template <typename T>
    static IOperand const *_make(T value, eOperandType type);

public:
    static IOperand const *create(eOperandType type, std::string const &value);
    static IOperand const *create(eOperandType type, double value);
    static IOperand const *create(eOperandType type, int64_t value);
};
