#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "../include/lexer.h"
#include "../include/parser.h"
#include "../include/ast.h"

static token current;

static char * token_type_lit[] = {

	// number literal
	"number",

	// stack operations
	"push",
	"pop",
	"peek",
	"sanitize",

	// relational operations
	"<",
	">",
	"==",
	"<>",
	"<=",
	">=",

	// arithmetic operations
	"+",
	"-",
	"*",
	"/",
	"^",

	// logical operators
	"not",
	"and",
	"or",
	"xor",
	"imply",
	"nimply",
	"vssize",
	"vpeek",
	"vempty",

	// control
	"if",
	"for",
	"while",

	// {} [] () ;
	"{",
	"}",
	"(",
	")",
	"[",
	"]",
	";",

	// misc
	"eof",
	"error"
};


static void advance() {
	current = next_token();
}

static int match(token_type t) {
	if (current.type == t) {
		advance();
		return 1;
	}
	return 0;
}

static void expect(token_type t) {
	if (!match(t)) {
		printf("parse error: expected token: %s\n", token_type_lit[t]);
		exit(1);
	}
}

node *parse_program() {
	advance(); // load first token, then proceed
	node *block = make_block();

	while (current.type != tok_eof) {
		block_add(block, parse_statement());
	}

	return block;
}


node *parse_statement() {
	// push
	if (match(tok_push)) {
		node *expr = parse_expression();
		expect(tok_semicolon);
		return make_unary(AST_PUSH, expr);
	}

	// pop
	if (match(tok_pop)) {
		expect(tok_semicolon);
		return make_op(AST_POP);
	}

	// peek
	if (match(tok_peek)) {
		expect(tok_semicolon);
		return make_op(AST_PEEK);
	}

	// sanitize
	if (match(tok_sanitize)) {
		expect(tok_semicolon);
		return make_op(AST_SANITIZE);
	}

	// if
	if (match(tok_if)) {
		return parse_if();
	}

	// for
	if (match(tok_for)) {
		return parse_for();
	}
	
	// while
	if (match(tok_while)) {
		return parse_while();
	}

	// block
	if (match(tok_lbrace)) {
		return parse_block();
	}

	// fallback: expression statement
	node *expr = parse_expression();
	expect(tok_semicolon);
	return make_unary(AST_EXPR_STMT, expr);
}


node *parse_expression() { return parse_implication(); }

node *parse_implication() {
	node *left = parse_logic_or();

	while (current.type == tok_imply || current.type == tok_nimply) {
		token_type op = current.type;
		advance();

		node *right = parse_logic_or();

		if (op == tok_imply)
			left = make_binary(AST_IMPLY, left, right);
		else
			left = make_binary(AST_NIMPLY, left, right);
	}

	return left;
}

node *parse_logic_or() {
	node *left = parse_logic_and();

	while (current.type == tok_or || current.type == tok_xor) {
		token_type op = current.type;
		advance();

		node *right = parse_logic_and();

		if (op == tok_or) left = make_binary(OP_OR, left, right);
		else left = make_binary(OP_XOR, left, right);
	}

	return left;
}

node *parse_logic_and() {
	node *left = parse_equality();

	while (current.type == tok_and) {
		token_type op = current.type;
		advance();

		node *right = parse_equality();

		left = make_binary(OP_AND, left, right);
	}

	return left;
}
node *parse_equality() {
	node *left = parse_relational();

	while (current.type == tok_eq || current.type == tok_neq) {
		token_type op = current.type;
		advance();
		node *right = parse_relational();

		if (op == tok_eq)
			left = make_binary(OP_EQ, left, right);
		else
			left = make_binary(OP_NEQ, left, right);
	}

	return left;
}
node *parse_relational() {
	node *left = parse_add();

	while (current.type == tok_gt || current.type == tok_lt || current.type == tok_ge || current.type == tok_le) {
		token_type op = current.type;
		advance();

		node *right = parse_add();

		if (op == tok_lt)  left = make_binary(OP_LT, left, right);
		if (op == tok_gt)  left = make_binary(OP_GT, left, right);
		if (op == tok_le)  left = make_binary(OP_LE, left, right);
		if (op == tok_ge)  left = make_binary(OP_GE, left, right);
	}

	return left;
}

node *parse_add() {
	node *left = parse_mul();

	while (current.type == tok_plus || current.type == tok_minus) {
		token_type op = current.type;
		advance();

		node *right = parse_mul();

		if (op == tok_plus) left = make_binary(OP_ADD, left, right);
		else left = make_binary(OP_SUB, left, right);
	}

	return left;
}

node *parse_mul() {
	node *left = parse_unary();

	while (current.type == tok_star || current.type == tok_slash || current.type == tok_caret) {
		token_type op = current.type;
		advance();

		node *right = parse_unary();

		if (op == tok_star) left = make_binary(OP_MUL, left, right);
		else if (op == tok_caret) left = make_binary(OP_POW, left, right);
		else left = make_binary(OP_DIV, left, right);
	}

	return left;
}

node *parse_unary() {

	// logical NOT
	if (current.type == tok_not) {
		advance();
		node *expr = parse_unary();
		return make_unary(AST_UNARY_NOT, expr);
	}

	// unary minus
	if (current.type == tok_minus) {
		advance();
		node *expr = parse_unary();
		return make_unary(AST_UNARY_NEGATE, expr);
	}

	return parse_primary();
}


node *parse_primary() {

	// numbers (literal)
	if (current.type == tok_number) {
		node *n = make_number(current.value);
		advance();
		return n;
	}
	
	if (current.type == tok_vpeek) {
		advance();
		return make_op(AST_VPEEK);
	}

	if (current.type == tok_vssize) {
		advance();
		return make_op(AST_VSSIZE);
	}

	if (current.type == tok_vempty) {
		advance();
		return make_op(AST_VEMPTY);
	}

	// parenthesized expression: ( expr )
	if (current.type == tok_lparen) {
		advance();
		node *expr = parse_expression();
		if (!match(tok_rparen)) {
			printf("parse error: expected ')'\n");
			exit(1);
		}
		return expr;
	}

	// fallback: error
	printf("parse error: unexpected token in primary: %s\n", token_type_lit[current.type]);
	exit(1);
}


node *parse_block() {
	node *b = make_block();

	while (current.type != tok_rbrace && current.type != tok_eof) {
		block_add(b, parse_statement());
	}

	expect(tok_rbrace);
	return b;
}


node *parse_if() {
	expect(tok_lparen);
	node *cond = parse_expression();
	expect(tok_rparen);

	expect(tok_lbrace);
	node *body = parse_block();

	node *n = calloc(1, sizeof(node));
	n->type = AST_IF;
	n->left = cond;
	n->right = body;

	return n;
}


node *parse_for() {
	expect(tok_lparen);
	node *count = parse_expression();
	expect(tok_rparen);

	expect(tok_lbrace);
	node *body = parse_block();

	node *n = calloc(1, sizeof(node));
	n->type = AST_FOR;
	n->left = count;
	n->right = body;

	return n;
}

node *parse_while() {
	expect(tok_lparen);
	node *condition = parse_expression();
	expect(tok_rparen);

	expect(tok_lbrace);
	node *body = parse_block();

	node *n = calloc(1, sizeof(node));
	n->type = AST_WHILE;
	n->left = condition;
	n->right = body;

	return n;
}