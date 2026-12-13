#include "vm/VM.hpp"
#include "operand/OperandFactory.hpp"
#include "exceptions.hpp"
#include <iostream>

VM::VM() {}

VM::~VM() {
    for (IOperand const *operand : _stack)
        delete operand;
    _stack.clear();
}

void VM::_push(IOperand const *operand) {
    _stack.push_back(operand);
}

IOperand const *VM::_pop(int line) {
    if (_stack.empty())
        throw EmptyStackException();
    (void)line;
    IOperand const *operand = _stack.back();
    _stack.pop_back();
    return operand;
}

IOperand const *VM::_top(int line) const {
    if (_stack.empty())
        throw EmptyStackException();
    (void)line;
    return _stack.back();
}

void VM::_exec_push(Instruction const &instr) {
    IOperand const *operand = OperandFactory::create(instr.operandType, instr.operandVal);
    _push(operand);
}

void VM::_exec_pop(Instruction const &instr) {
    IOperand const *operand = _pop(instr.line);
    delete operand;
}

void VM::_exec_dump() {
    for (int i = static_cast<int>(_stack.size()) - 1; i >= 0; i--)
        std::cout << _stack[static_cast<size_t>(i)]->toString() << "\n";
}

void VM::_exec_assert(Instruction const &instr) {
    IOperand const *top = _top(instr.line);

    if (top->getType() != instr.operandType)
        throw AssertException();

    IOperand const *expected = OperandFactory::create(instr.operandType, instr.operandVal);

    bool equal;
    if (instr.operandType <= Int32)
        equal = (top->toLong() == expected->toLong());
    else
        equal = (top->toDouble() == expected->toDouble());

    delete expected;

    if (!equal)
        throw AssertException();
}

void VM::_exec_arith(Instruction const &instr) {
    if (_stack.size() < 2)
        throw StackUnderflowException();

    IOperand const *right  = _pop(instr.line);
    IOperand const *left   = _pop(instr.line);
    IOperand const *result = nullptr;

    switch (instr.type) {
        case ADD: result = *left + *right; break;
        case SUB: result = *left - *right; break;
        case MUL: result = *left * *right; break;
        case DIV: result = *left / *right; break;
        case MOD: result = *left % *right; break;
        default: break;
    }

    delete left;
    delete right;
    _push(result);
}

void VM::_exec_print(Instruction const &instr) {
    IOperand const *top = _top(instr.line);
    if (top->getType() != Int8)
        throw WrongTypeException("print requires int8");
    std::cout << static_cast<char>(top->toLong());
}

void VM::executeFile(ParseResult const &result) {
    for (Instruction const &instr : result.instructions) {
        switch (instr.type) {
            case PUSH:   _exec_push(instr);   break;
            case POP:    _exec_pop(instr);    break;
            case DUMP:   _exec_dump();        break;
            case ASSERT: _exec_assert(instr); break;
            case ADD: case SUB: case MUL: case DIV: case MOD:
                _exec_arith(instr);
                break;
            case PRINT:  _exec_print(instr);  break;
            case EXIT:   return;
            default:     break;
        }
    }
}

bool VM::executeOne(Instruction const &instr) {
    switch (instr.type) {
        case PUSH:   _exec_push(instr);   break;
        case POP:    _exec_pop(instr);    break;
        case DUMP:   _exec_dump();        break;
        case ASSERT: _exec_assert(instr); break;
        case ADD: case SUB: case MUL: case DIV: case MOD:
            _exec_arith(instr);
            break;
        case PRINT:  _exec_print(instr);  break;
        case EXIT:   return true;
        default:     break;
    }
    return false;
}
