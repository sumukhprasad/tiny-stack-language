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

node *make_binary(ast_type t, node *l, node *r) {
	node *n = calloc(1, sizeof(node));
	n->type = t;
	n->left = l;
	n->right = r;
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