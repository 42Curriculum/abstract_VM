#include "parsing/Parser.hpp"
#include "exceptions.hpp"

static eOperandType promote(eOperandType a, eOperandType b) {
    return (a > b) ? a : b;
}

ParseResult Parser::parse(std::vector<Instruction> instructions) {
    std::vector<eOperandType> type_stack;
    bool found_exit = false;

    for (Instruction const &instr : instructions) {
        int line_num = instr.line;

        switch (instr.type) {
            case PUSH:
                type_stack.push_back(instr.operandType);
                break;

            case POP:
                if (type_stack.empty())
                    throw ParseException(line_num, "pop on empty stack");
                type_stack.pop_back();
                break;

            case DUMP:
                break;

            case ASSERT:
                if (type_stack.empty())
                    throw ParseException(line_num, "assert on empty stack");
                if (type_stack.back() != instr.operandType)
                    throw ParseException(line_num,
                        std::string("assert type mismatch: stack top is ") +
                        OPERAND_TYPE_NAMES[type_stack.back()] + " but expected " +
                        OPERAND_TYPE_NAMES[instr.operandType]);
                break;

            case ADD: case SUB: case MUL: case DIV: case MOD:
                if (type_stack.size() < 2)
                    throw ParseException(line_num, "binary operation on fewer than two values");
                {
                    eOperandType top   = type_stack.back(); type_stack.pop_back();
                    eOperandType below = type_stack.back(); type_stack.pop_back();
                    type_stack.push_back(promote(top, below));
                }
                break;

            case PRINT:
                if (type_stack.empty())
                    throw ParseException(line_num, "print on empty stack");
                if (type_stack.back() != Int8)
                    throw ParseException(line_num,
                        std::string("print requires int8 on top; got ") +
                        OPERAND_TYPE_NAMES[type_stack.back()]);
                break;

            case EXIT:
                found_exit = true;
                goto analysis_done;

            default:
                break;
        }
    }

analysis_done:
    if (!found_exit)
        throw NoExitException();

    ParseResult result;
    result.instructions = std::move(instructions);
    return result;
}
