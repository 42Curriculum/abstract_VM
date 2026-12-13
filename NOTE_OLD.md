Lexer / Parser
or
Just a stack

Stack max -> allocated
Don't need a symtab >:(

Stack size
Var Node : start , size, next


1 | 2 | A -> 3 | 4 | M -> 5 | 6 | 7 | D | <- 6| V | X

|N : 0, 32, NULL| -> _0
|N : 1, 32, _0  | -> _1

            0        1        2
Vars : |001001011|01011011|0011000|...|

push int32(42)
push int32(33)
add
push float(44.55)

mul

push double(42.42)
push int32(42)

dump

pop

assert double(42.42)

exit