
PROGRAM       → STATEMENT*

STATEMENT     → VAR_DECL
              | ASSIGNMENT
              | PRINT_STMT

VAR_DECL      → TYPE IDENTIFIER "=" EXPRESSION ";"

TYPE          → "string"
              | "int"

ASSIGNMENT    → IDENTIFIER "=" EXPRESSION ";"

PRINT_STMT    → "print" "(" EXPRESSION ")" ";"

EXPRESSION    → TERM ( "+" TERM )*

TERM          → STRING_LITERAL
              | INTEGER
              | IDENTIFIER
              | FUNCTION_CALL
              | "(" EXPRESSION ")"

FUNCTION_CALL → "length" "(" EXPRESSION ")"
              | "substring" "(" EXPRESSION "," EXPRESSION "," EXPRESSION ")"
              | "compare" "(" EXPRESSION "," EXPRESSION ")"
