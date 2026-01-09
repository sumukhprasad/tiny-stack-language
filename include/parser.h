#pragma once
#include "ast.h"

node *parse_program();

// statements
node *parse_statement();
node *parse_block();
node *parse_if();
node *parse_for();
node *parse_while();

// expressions
node *parse_expression();
node *parse_implication();
node *parse_logic_or();
node *parse_logic_and();
node *parse_equality();
node *parse_relational();
node *parse_add();
node *parse_mul();
node *parse_unary();
node *parse_primary();