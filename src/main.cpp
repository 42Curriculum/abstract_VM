#include <iostream>
#include <fstream>
#include <string>
#include "parsing/Lexer.hpp"
#include "parsing/Parser.hpp"
#include "vm/VM.hpp"
#include "exceptions.hpp"

static void runFile(char const *filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open file '" << filename << "'\n";
        return;
    }

    std::vector<Instruction> tokens = Lexer::tokenize(file, false);
    ParseResult result = Parser::parse(std::move(tokens));

    VM vm;
    vm.executeFile(result);
}

static void runInterpreter() {
    VM vm;
    std::string line;
    int  line_num = 0;
    bool exited   = false;

    while (std::getline(std::cin, line)) {
        line_num++;

        if (line == ";;") {
            if (!exited)
                std::cerr << "Error: " << NoExitException().what() << "\n";
            return;
        }

        Instruction instr;
        try {
            instr = Lexer::tokenizeLine(line, line_num);
        } catch (AVMException const &e) {
            std::cerr << "Error: " << e.what() << "\n";
            return;
        }

        if (instr.type == INSTRUCTION_TYPE_COUNT)
            continue;

        try {
            bool done = vm.executeOne(instr);
            if (done) {
                exited = true;
                return;
            }
        } catch (AVMException const &e) {
            std::cerr << "Error: " << e.what() << "\n";
            return;
        }
    }

    if (!exited)
        std::cerr << "Error: " << NoExitException().what() << "\n";
}

int main(int argc, char **argv) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [file]\n";
        return 1;
    }

    try {
        if (argc == 2)
            runFile(argv[1]);
        else
            runInterpreter();
    } catch (AVMException const &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
