# AbstractVM

![Output](out.png)

## Build & Usage

```sh
make
./avm [file.avm]   # run a file OR
./avm              # read from stdin, end input with ;;
```

Errors print to stderr.

---

## Types

| Types    | 
|----------|
| `int8`   |
| `int16`  |
| `int32`  |
| `float`  | 
| `double` |

## Instructions

```
push type(v)    assert type(v)
pop             add   sub   mul   div   mod
dump            print
exit
```

Values use the form `type(value)` EX:`push int32(42)`, `push float(3.14)`.  
Comments start with `;`.

---

## How it works

The file is read line by line. The **lexer** tokenizes each line into an `Instruction` which holds the instruction type, an optional operand type enum, and the raw value string.

The **parser** does a single-pass simulation of the type stack over the full instruction list. It catches errors (pop on empty stack, missing `exit`, type mismatches on `assert`/`print`, etc...) before anything runs. It also pre-allocates a pool for all operand values and creates the `IOperand` objects for every `push`.

The **VM** then walks the validated instruction list and executes each one.
