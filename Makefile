NAME     = avm
CXX      = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -I include

SRC =	src/main.cpp \
	src/operand/OperandFactory.cpp \
	src/parsing/Lexer.cpp \
	src/parsing/Parser.cpp \
	src/vm/VM.cpp

OBJ = $(patsubst src/%.cpp, obj/%.o, $(SRC))

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)

obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
