--- Lexer ------

- Get line
- Strip whitespace, comments
- Struct : Int OP, char *num
- Errors: Invalid chars, invalid instruction, invalid OP + num combo, is exit last

--- Parser -----

- Keep track of bytes to alloc, stack size
- Check if num would overflow, create IOperand w correct type
- Check if stack would be empty on pop / add | sub | mult has < 2 vals / 
- Check if divide , modulo by 0
- Alloc : var [], IOperand []

--- Exec ------

- Var ptr, Ioperand ptr
- Ioperand has T *val; T * at var ptr;
