#pragma once
#include <stdexcept>
#include <string>

class AVMException : public std::exception {
protected:
    std::string _msg;
public:
    explicit AVMException(std::string const &msg) : _msg(msg) {}
    char const *what() const noexcept override { return _msg.c_str(); }
    virtual ~AVMException() = default;
};

class LexerException : public AVMException {
public:
    LexerException(int line, std::string const &msg)
        : AVMException("Lexer error at line " + std::to_string(line) + ": " + msg) {}
};

class ParseException : public AVMException {
public:
    ParseException(int line, std::string const &msg)
        : AVMException("Parse error at line " + std::to_string(line) + ": " + msg) {}
    explicit ParseException(std::string const &msg)
        : AVMException("Parse error: " + msg) {}
};

class OverflowException : public AVMException {
public:
    explicit OverflowException(std::string const &type_name)
        : AVMException("Overflow: value out of range for type " + type_name) {}
};

class UnderflowException : public AVMException {
public:
    explicit UnderflowException(std::string const &type_name)
        : AVMException("Underflow: value out of range for type " + type_name) {}
};

class DivisionByZeroException : public AVMException {
public:
    DivisionByZeroException()
        : AVMException("Division or modulo by zero") {}
};

class AssertException : public AVMException {
public:
    AssertException()
        : AVMException("Assert failed: value or type mismatch") {}
};

class EmptyStackException : public AVMException {
public:
    EmptyStackException()
        : AVMException("Instruction used on an empty stack") {}
};

class StackUnderflowException : public AVMException {
public:
    StackUnderflowException()
        : AVMException("Stack has fewer than two values for binary operation") {}
};

class NoExitException : public AVMException {
public:
    NoExitException()
        : AVMException("Program has no exit instruction") {}
};

class WrongTypeException : public AVMException {
public:
    explicit WrongTypeException(std::string const &msg)
        : AVMException("Wrong type: " + msg) {}
};
