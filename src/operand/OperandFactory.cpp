#include "operand/OperandFactory.hpp"
#include "operand/Operand.hpp"
#include "exceptions.hpp"
#include <cstdint>
#include <cmath>
#include <stdexcept>
#include <climits>

template <typename T>
IOperand const *OperandFactory::_make(T value, eOperandType type) {
    return new Operand<T>(value, type);
}

IOperand const *OperandFactory::create(eOperandType type, std::string const &value) {
    try {
        switch (type) {
            case Int8: {
                long long v = std::stoll(value);
                if (v < -128 || v > 127)
                    throw OverflowException(OPERAND_TYPE_NAMES[0]);
                return _make<int8_t>(static_cast<int8_t>(v), type);
            }
            case Int16: {
                long long v = std::stoll(value);
                if (v < -32768 || v > 32767)
                    throw OverflowException(OPERAND_TYPE_NAMES[1]);
                return _make<int16_t>(static_cast<int16_t>(v), type);
            }
            case Int32: {
                long long v = std::stoll(value);
                if (v < INT32_MIN || v > INT32_MAX)
                    throw OverflowException(OPERAND_TYPE_NAMES[2]);
                return _make<int32_t>(static_cast<int32_t>(v), type);
            }
            case Float: {
                float v = std::stof(value);
                if (std::isinf(v))
                    throw OverflowException(OPERAND_TYPE_NAMES[3]);
                return _make<float>(v, type);
            }
            case Double: {
                double v = std::stod(value);
                if (std::isinf(v))
                    throw OverflowException(OPERAND_TYPE_NAMES[4]);
                return _make<double>(v, type);
            }
            default:
                throw AVMException("Unknown operand type");
        }
    } catch (std::out_of_range const &) {
        throw OverflowException(OPERAND_TYPE_NAMES[static_cast<int>(type)]);
    } catch (std::invalid_argument const &) {
        throw AVMException("Invalid numeric value: " + value);
    }
}

IOperand const *OperandFactory::create(eOperandType type, double value) {
    if (std::isinf(value) || std::isnan(value))
        throw OverflowException(OPERAND_TYPE_NAMES[static_cast<int>(type)]);
    switch (type) {
        case Int8:
            if (value < -128.0 || value > 127.0)
                throw OverflowException(OPERAND_TYPE_NAMES[0]);
            return _make<int8_t>(static_cast<int8_t>(value), type);
        case Int16:
            if (value < -32768.0 || value > 32767.0)
                throw OverflowException(OPERAND_TYPE_NAMES[1]);
            return _make<int16_t>(static_cast<int16_t>(value), type);
        case Int32:
            if (value < static_cast<double>(INT32_MIN) || value > static_cast<double>(INT32_MAX))
                throw OverflowException(OPERAND_TYPE_NAMES[2]);
            return _make<int32_t>(static_cast<int32_t>(value), type);
        case Float: {
            float fv = static_cast<float>(value);
            if (std::isinf(fv))
                throw OverflowException(OPERAND_TYPE_NAMES[3]);
            return _make<float>(fv, type);
        }
        case Double:
            return _make<double>(value, type);
        default:
            throw AVMException("Unknown operand type");
    }
}

IOperand const *OperandFactory::create(eOperandType type, int64_t value) {
    switch (type) {
        case Int8:
            if (value < -128 || value > 127)
                throw OverflowException(OPERAND_TYPE_NAMES[0]);
            return _make<int8_t>(static_cast<int8_t>(value), type);
        case Int16:
            if (value < -32768 || value > 32767)
                throw OverflowException(OPERAND_TYPE_NAMES[1]);
            return _make<int16_t>(static_cast<int16_t>(value), type);
        case Int32:
            if (value < INT32_MIN || value > INT32_MAX)
                throw OverflowException(OPERAND_TYPE_NAMES[2]);
            return _make<int32_t>(static_cast<int32_t>(value), type);
        case Float:
            return _make<float>(static_cast<float>(value), type);
        case Double:
            return _make<double>(static_cast<double>(value), type);
        default:
            throw AVMException("Unknown operand type");
    }
}
