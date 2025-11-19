#include <stdio.h>
#include <stdlib.h>
#include "../include/ast.h"

node *make_number(int v) {
	node *n = calloc(1, sizeof(node));
	n->type = AST_NUMBER;
	n->value = v;
	return n;
}

node *make_unary(ast_type t, node *child) {
	node *n = calloc(1, sizeof(node));
	n->type = t;
	n->child = child;
	return n;
}

node *make_binary(op_type op, node *l, node *r) {
	node *n = calloc(1, sizeof(node));
	n->type = AST_BINARY;
	n->left = l;
	n->right = r;
	n->op = op;
	return n;
}

node *make_op(ast_type t) {
	node *n = calloc(1, sizeof(node));
	n->type = t;
	return n;
}

node *make_block() {
	node *n = calloc(1, sizeof(node));
	n->type = AST_BLOCK;
	n->stmts = NULL;
	n->stmt_count = 0;
	return n;
}

void block_add(node *block, node *stmt) {
	block->stmts = realloc(
		block->stmts,
		sizeof(node*) * (block->stmt_count + 1)
	);
	block->stmts[block->stmt_count++] = stmt;
}


static void pad(int indent) {
	for (int i = 0; i < indent; i++) printf("  ");
}

void print_ast(node *n, int indent) {
	if (!n) return;

	pad(indent);

	switch (n->type) {
		case AST_NUMBER:
			printf("NUMBER(%d)\n", n->value);
			return;
			
		case AST_VPEEK:   printf("vpeek\n"); return;
		case AST_VSSIZE:  printf("vssize\n"); return;
		case AST_VEMPTY:  printf("vempty\n"); return;
		
		case AST_PUSH:
			printf("PUSH\n");
			print_ast(n->child, indent+1);
			return;

		case AST_POP:
			printf("POP\n");
			return;

		case AST_PEEK:
			printf("PEEK\n");
			return;

		case AST_SANITIZE:
			printf("SANITIZE\n");
			return;

		case AST_UNARY_NOT:
			printf("NOT\n");
			print_ast(n->child, indent+1);
			return;

		case AST_UNARY_NEGATE:
			printf("NEG\n");
			print_ast(n->child, indent+1);
			return;

		case AST_BINARY:
			printf("BINOP\n");
			print_ast(n->left, indent+1);
			print_ast(n->right, indent+1);
			return;

		case AST_IMPLY:
			printf("IMPLY\n");
			print_ast(n->left, indent+1);
			print_ast(n->right, indent+1);
			return;

		case AST_NIMPLY:
			printf("NIMPLY\n");
			print_ast(n->left, indent+1);
			print_ast(n->right, indent+1);
			return;

		case AST_IF:
			printf("IF\n");
			pad(indent+1); printf("cond:\n");
			print_ast(n->left, indent+2);
			pad(indent+1); printf("body:\n");
			print_ast(n->right, indent+2);
			return;

		case AST_FOR:
			printf("FOR\n");
			pad(indent+1); printf("count:\n");
			print_ast(n->left, indent+2);
			pad(indent+1); printf("body:\n");
			print_ast(n->right, indent+2);
			return;

		case AST_WHILE:
			printf("WHILE\n");
			pad(indent+1); printf("condition:\n");
			print_ast(n->left, indent+2);
			pad(indent+1); printf("body:\n");
			print_ast(n->right, indent+2);
			return;

		case AST_BLOCK:
			printf("BLOCK\n");
			for (int i = 0; i < n->stmt_count; i++)
				print_ast(n->stmts[i], indent+1);
			return;

		case AST_EXPR_STMT:
			printf("EXPR_STMT\n");
			print_ast(n->child, indent+1);
			return;
	}
}