#pragma once

typedef enum {
	// literals
	AST_NUMBER,

	// stack ops
	AST_PUSH,
	AST_POP,
	AST_PEEK,
	AST_SANITIZE,

	// expressions
	AST_IMPLY,
	AST_NIMPLY,
	AST_BINARY,
	AST_UNARY_NOT,
	AST_UNARY_NEGATE,
	AST_VPEEK,
	AST_VSSIZE,
	AST_VEMPTY,

	// control flow
	AST_IF,
	AST_FOR,
	AST_WHILE,

	// blocks / sequences
	AST_BLOCK,
	AST_EXPR_STMT,

} ast_type;

typedef enum {
	OP_ADD,
	OP_SUB,
	OP_MUL,
	OP_DIV,
	OP_POW,
	OP_LT,
	OP_GT,
	OP_LE,
	OP_GE,
	OP_EQ,
	OP_NEQ,
	OP_AND,
	OP_OR,
	OP_XOR
} op_type;

typedef struct node {
	ast_type type;

	// for numbers
	int value;

	// unary op
	struct node *child;

	// binary op
	struct node *left;
	struct node *right;
	
	// op metadata
	op_type op;

	// for blocks
	struct node **stmts;
	int stmt_count;

} node;

// constructors
node *make_number(int v);
node *make_unary(ast_type t, node *child);
node *make_binary(op_type op, node *l, node *r);
node *make_op(ast_type t);	 // for pop, peek, sanitize
node *make_block();
void block_add(node *block, node *stmt);
void print_ast(node *n, int indent);