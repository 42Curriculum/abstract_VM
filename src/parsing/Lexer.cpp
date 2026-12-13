#include "parsing/Lexer.hpp"
#include "exceptions.hpp"
#include <cctype>

static constexpr char const *INSTR_NAMES[11] = {
    "push", "pop", "dump", "assert",
    "add", "sub", "mul", "div", "mod",
    "print", "exit"
};


static void trim(std::string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) { s.clear(); return; }
    size_t end = s.find_last_not_of(" \t\r\n");
    s = s.substr(start, end - start + 1);
}

static std::string strip_comment(std::string const &line) {
    size_t pos = line.find(';');
    if (pos == std::string::npos)
        return line;
    return line.substr(0, pos);
}

Instruction Lexer::tokenizeLine(std::string const &raw_line, int line_num) {
    std::string line = strip_comment(raw_line);
    trim(line);

    if (line.empty())
        return {INSTRUCTION_TYPE_COUNT, false, Int8, "", line_num};

    size_t first_space = line.find_first_of(" \t");
    std::string name = (first_space == std::string::npos) ? line : line.substr(0, first_space);

    eInstructionType instruction_type = INSTRUCTION_TYPE_COUNT;
    for (int i = 0; i < 11; i++) {
        if (name == INSTR_NAMES[i]) {
            instruction_type = static_cast<eInstructionType>(i);
            break;
        }
    }
    if (instruction_type == INSTRUCTION_TYPE_COUNT)
        throw LexerException(line_num, "Unknown instruction '" + name + "'");

    bool requires_operand = (instruction_type == PUSH || instruction_type == ASSERT);

    if (!requires_operand) {
        if (first_space != std::string::npos) {
            std::string rest = line.substr(first_space);
            trim(rest);
            if (!rest.empty())
                throw LexerException(line_num, "'" + name + "' takes no operand");
        }
        return {instruction_type, false, Int8, "", line_num};
    }

    if (first_space == std::string::npos)
        throw LexerException(line_num, "'" + name + "' requires an operand");

    std::string rest = line.substr(first_space);
    trim(rest);

    size_t open_paren = rest.find('(');
    if (open_paren == std::string::npos)
        throw LexerException(line_num, "Expected '(' in operand");

    std::string type_name  = rest.substr(0, open_paren);
    std::string after_open = rest.substr(open_paren + 1);

    size_t close_paren = after_open.find(')');
    if (close_paren == std::string::npos)
        throw LexerException(line_num, "Missing ')' in operand");

    std::string trailing = after_open.substr(close_paren + 1);
    trim(trailing);
    if (!trailing.empty())
        throw LexerException(line_num, "Unexpected content after operand");

    std::string value = after_open.substr(0, close_paren);

    eOperandType operand_type = static_cast<eOperandType>(-1);
    for (int i = 0; i < 5; i++) {
        if (type_name == OPERAND_TYPE_NAMES[i]) {
            operand_type = static_cast<eOperandType>(i);
            break;
        }
    }
    if (static_cast<int>(operand_type) == -1)
        throw LexerException(line_num, "Unknown type '" + type_name + "'");

    if (value.empty())
        throw LexerException(line_num, "Empty value");

    bool is_integer_type = (operand_type <= Int32);
    size_t start_idx = 0;
    if (value[0] == '-') {
        start_idx = 1;
        if (start_idx >= value.size())
            throw LexerException(line_num, "Invalid value '-'");
    }
    bool has_decimal = false;
    for (size_t i = start_idx; i < value.size(); i++) {
        if (value[i] == '.') {
            if (has_decimal)
                throw LexerException(line_num, "Multiple '.' in value");
            has_decimal = true;
        } else if (!std::isdigit(static_cast<unsigned char>(value[i]))) {
            throw LexerException(line_num, "Invalid character in value: '" + value + "'");
        }
    }
    if (!std::isdigit(static_cast<unsigned char>(value[start_idx])))
        throw LexerException(line_num, "Invalid value: '" + value + "'");
    if (is_integer_type && has_decimal)
        throw LexerException(line_num, "Integer type '" + type_name + "' cannot have decimal value");

    return {instruction_type, true, operand_type, value, line_num};
}

std::vector<Instruction> Lexer::tokenize(std::istream &input, bool is_stdin) {
    std::vector<Instruction> result;
    std::string line;
    int line_num = 0;

    while (std::getline(input, line)) {
        line_num++;

        if (is_stdin && line == ";;")
            return result;

        Instruction instr = tokenizeLine(line, line_num);
        if (instr.type == INSTRUCTION_TYPE_COUNT)
            continue;

        result.push_back(instr);
    }
    return result;
}
