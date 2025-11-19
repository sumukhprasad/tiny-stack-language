#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../include/ast.h"
#include "../include/stack.h"
#include "../include/runtime.h"


static int truthy(int v) {
	return v != 0;
}


static int eval(node *n) {
	switch (n->type) {

		case AST_NUMBER:
			return n->value;

		case AST_UNARY_NEGATE:
			return -eval(n->child);

		case AST_UNARY_NOT:
			return !truthy(eval(n->child));

		case AST_VPEEK:
			return stack_peek();

		case AST_VSSIZE:
			return stack_size();

		case AST_VEMPTY:
			return stack_size()==0 ? 1 : 0;

		case AST_BINARY: {
			int l = eval(n->left);
			int r = eval(n->right);
			switch (n->op) {
				case OP_ADD: return l + r;
				case OP_SUB: return l - r;
				case OP_MUL: return l * r;
				case OP_DIV: 
					if (r == 0) {
						printf("div by zero\n");
						exit(1);
					}
					return l / r;
				case OP_POW: return pow(l, r);
				case OP_LT: return l < r;
				case OP_GT: return l > r;
				case OP_LE: return l <= r;
				case OP_GE: return l >= r;
				case OP_EQ: return l == r;
				case OP_NEQ: return l != r;
				case OP_AND: return truthy(l) && truthy(r);
				case OP_OR:  return truthy(l) || truthy(r);
				case OP_XOR: return truthy(l) ^ truthy(r);
			}
		}

		case AST_IMPLY: {
			int l = truthy(eval(n->left));
			int r = truthy(eval(n->right));
			return (!l) || r;
		}

		case AST_NIMPLY: {
			int l = truthy(eval(n->left));
			int r = truthy(eval(n->right));
			// l AND NOT r
			return l && !r;
		}

		default:
			printf("runtime error: invalid expr node %d\n", n->type);
			exit(1);
	}
}

static void exec_block(node *n) {
	for (int i = 0; i < n->stmt_count; i++) {
		exec(n->stmts[i]);
	}
}

void exec(node *n) {

	switch (n->type) {

		case AST_PUSH:
			stack_push(eval(n->child));
			return;

		case AST_POP:
			stack_pop();
			return;

		case AST_PEEK:
			printf("%d\n", stack_peek());
			return;

		case AST_SANITIZE:
			stack_clear();
			return;

		case AST_IF:
			if (truthy(eval(n->left)))
				exec_block(n->right);
			return;

		case AST_FOR: {
			int count = eval(n->left);
			for (int i = 0; i < count; i++)
				exec_block(n->right);
			return;
		}
		
		case AST_WHILE: {
			while (eval(n->left))
				exec_block(n->right);
			return;
		}
		
		case AST_BLOCK:
			exec_block(n);
			return;

		case AST_EXPR_STMT:
			eval(n->child);
			return;

		default:
			printf("runtime error: unknown statement %d\n", n->type);
			exit(1);
	}
}