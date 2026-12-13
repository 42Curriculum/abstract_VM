#pragma once
#include <sstream>
#include <cmath>
#include <cstdint>
#include <limits>
#include "operand/IOperand.hpp"
#include "operand/OperandFactory.hpp"
#include "exceptions.hpp"
#include "structs.hpp"

template <typename T>
class Operand : public IOperand {
    T            _value;
    eOperandType _type;
    mutable std::string _str;

    void _update_str() const {
        std::ostringstream oss;
        if (_type == Int8)
            oss << static_cast<int32_t>(_value);
        else
            oss << _value;
        _str = oss.str();
    }

    static char const *_type_name(eOperandType type) {
        return OPERAND_TYPE_NAMES[static_cast<int>(type)];
    }

    eOperandType _result_type(IOperand const &rhs) const {
        return (_type > rhs.getType()) ? _type : rhs.getType();
    }

    static int64_t _int_arith(eInstructionType op, int64_t left_val, int64_t right_val, eOperandType promoted_type) {
        if (promoted_type == Int8) {
            int8_t left   = static_cast<int8_t>(left_val);
            int8_t right  = static_cast<int8_t>(right_val);
            int8_t result = 0;
            bool   overflow = false;

            if (op == ADD)      overflow = __builtin_add_overflow(left, right, &result);
            else if (op == SUB) overflow = __builtin_sub_overflow(left, right, &result);
            else if (op == MUL) overflow = __builtin_mul_overflow(left, right, &result);
            else if (op == DIV) {
                overflow = (right == -1 && left == std::numeric_limits<int8_t>::min());
                if (!overflow) result = left / right;
            }
            else if (op == MOD) {
                if (right == -1 && left == std::numeric_limits<int8_t>::min()) result = 0;
                else result = left % right;
            }
            if (overflow) throw OverflowException(_type_name(Int8));
            return static_cast<int64_t>(result);
        }

        if (promoted_type == Int16) {
            int16_t left   = static_cast<int16_t>(left_val);
            int16_t right  = static_cast<int16_t>(right_val);
            int16_t result = 0;
            bool    overflow = false;

            if (op == ADD)      overflow = __builtin_add_overflow(left, right, &result);
            else if (op == SUB) overflow = __builtin_sub_overflow(left, right, &result);
            else if (op == MUL) overflow = __builtin_mul_overflow(left, right, &result);
            else if (op == DIV) {
                overflow = (right == -1 && left == std::numeric_limits<int16_t>::min());
                if (!overflow) result = left / right;
            }
            else if (op == MOD) {
                if (right == -1 && left == std::numeric_limits<int16_t>::min()) result = 0;
                else result = left % right;
            }
            if (overflow) throw OverflowException(_type_name(Int16));
            return static_cast<int64_t>(result);
        }

        // Int32
        {
            int32_t left   = static_cast<int32_t>(left_val);
            int32_t right  = static_cast<int32_t>(right_val);
            int32_t result = 0;
            bool    overflow = false;

            if (op == ADD)      overflow = __builtin_add_overflow(left, right, &result);
            else if (op == SUB) overflow = __builtin_sub_overflow(left, right, &result);
            else if (op == MUL) overflow = __builtin_mul_overflow(left, right, &result);
            else if (op == DIV) {
                overflow = (right == -1 && left == std::numeric_limits<int32_t>::min());
                if (!overflow) result = left / right;
            }
            else if (op == MOD) {
                if (right == -1 && left == std::numeric_limits<int32_t>::min()) result = 0;
                else result = left % right;
            }
            if (overflow) throw OverflowException(_type_name(Int32));
            return static_cast<int64_t>(result);
        }
    }

    static double _float_arith(eInstructionType op, double left_val, double right_val, eOperandType promoted_type) {
        double result;
        if (op == ADD)      result = left_val + right_val;
        else if (op == SUB) result = left_val - right_val;
        else if (op == MUL) result = left_val * right_val;
        else if (op == DIV) result = left_val / right_val;
        else                result = std::fmod(left_val, right_val);

        if (std::isinf(result) || std::isnan(result))
            throw OverflowException(_type_name(promoted_type));
        return result;
    }

public:
    Operand(T value, eOperandType type) : _value(value), _type(type) {
        _update_str();
    }

    int          getPrecision() const override { return static_cast<int>(_type); }
    eOperandType getType()      const override { return _type; }
    double       toDouble()     const override { return static_cast<double>(_value); }
    int64_t      toLong()       const override { return static_cast<int64_t>(_value); }

    std::string const &toString() const override {
        _update_str();
        return _str;
    }

    IOperand const *operator+(IOperand const &rhs) const override {
        eOperandType result_type = _result_type(rhs);
        if (result_type <= Int32)
            return OperandFactory::create(result_type, _int_arith(ADD, toLong(), rhs.toLong(), result_type));
        return OperandFactory::create(result_type, _float_arith(ADD, toDouble(), rhs.toDouble(), result_type));
    }

    IOperand const *operator-(IOperand const &rhs) const override {
        eOperandType result_type = _result_type(rhs);
        if (result_type <= Int32)
            return OperandFactory::create(result_type, _int_arith(SUB, toLong(), rhs.toLong(), result_type));
        return OperandFactory::create(result_type, _float_arith(SUB, toDouble(), rhs.toDouble(), result_type));
    }

    IOperand const *operator*(IOperand const &rhs) const override {
        eOperandType result_type = _result_type(rhs);
        if (result_type <= Int32)
            return OperandFactory::create(result_type, _int_arith(MUL, toLong(), rhs.toLong(), result_type));
        return OperandFactory::create(result_type, _float_arith(MUL, toDouble(), rhs.toDouble(), result_type));
    }

    IOperand const *operator/(IOperand const &rhs) const override {
        if (rhs.toDouble() == 0.0)
            throw DivisionByZeroException();
        eOperandType result_type = _result_type(rhs);
        if (result_type <= Int32)
            return OperandFactory::create(result_type, _int_arith(DIV, toLong(), rhs.toLong(), result_type));
        return OperandFactory::create(result_type, _float_arith(DIV, toDouble(), rhs.toDouble(), result_type));
    }

    IOperand const *operator%(IOperand const &rhs) const override {
        if (rhs.toDouble() == 0.0)
            throw DivisionByZeroException();
        eOperandType result_type = _result_type(rhs);
        if (result_type <= Int32)
            return OperandFactory::create(result_type, _int_arith(MOD, toLong(), rhs.toLong(), result_type));
        return OperandFactory::create(result_type, _float_arith(MOD, toDouble(), rhs.toDouble(), result_type));
    }
};
