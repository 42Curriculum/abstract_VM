#pragma once
#include <string>
#include <cstdint>
#include "structs.hpp"

class IOperand {
public:
    virtual int             getPrecision() const = 0;
    virtual eOperandType    getType()      const = 0;
    virtual double          toDouble()     const = 0;
    virtual int64_t         toLong()       const = 0;
    virtual IOperand const *operator+(IOperand const &rhs) const = 0;
    virtual IOperand const *operator-(IOperand const &rhs) const = 0;
    virtual IOperand const *operator*(IOperand const &rhs) const = 0;
    virtual IOperand const *operator/(IOperand const &rhs) const = 0;
    virtual IOperand const *operator%(IOperand const &rhs) const = 0;
    virtual std::string const &toString() const = 0;
    virtual ~IOperand() = default;
};
