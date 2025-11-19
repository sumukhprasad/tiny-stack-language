# TSL Grammar Definition


```
program           -> statement* EOF

statement         -> stack_statement ";"
                     | if_statement
		           | for_statement
		           | expression ";"

stack_statement   -> "push" expr ";"
                     | "pop" ";"
                     | "peek" ";"
                     | "sanitize" ";"

if_statament      -> "if" "(" expression ")" block
for_statament     -> "for" "(" expression ")" block

block             -> "{" statement* "}"

expression        -> implication
implication       -> logic_or (("imply" | "nimply") logic_or)*
logic_or          -> logic_and ("or" logic_and)*
logic_and         -> equality ("and" equality)*
equality          -> relational (("==" | "<>" ) relational)*
relational        -> add (("<" | ">" | "<=" | ">=") add)*
add               -> mul (("+" | "-") mul)*
mul               -> unary (("*" | "/") unary)*
unary             -> ("not" | "-") unary
                     | primary

primary           -> NUMBER
                     | "(" expr ")"
```


Literals available for use in expressions --

```
vpeek             -> value if peek is evaluated then
vssize            -> current size of stack
vempty            -> boolean, is the stack empty
```