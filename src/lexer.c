#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/lexer.h"

static const char *src;
static const char *cur;



void init_lexer(const char *input) {
	src = input;
	cur = input;
}



/*
Helper functions
================
 
*/
static char peek() {
	return *cur;
}

static char peek_next() {
	return cur[1];
}

static char advance() {
	return *cur++;
}

static int match(char c) {
	if (*cur == c) {
		cur++;
		return 1;
	}
	return 0;
}

static void skip_ws() {
	for (;;) {
		char c = peek();
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
			advance();
		} else {
			break;
		}
	}
}

static token make_token(token_type t_type, const char *start, int length) {
	token t;
	
	t.type = t_type;
	t.start = start;
	t.length = length;
	
	return t;
}

static token make_number_token(int value, const char *start, int length) {
	token t;
	
	t.type = tok_number;
	t.value = value;
	t.start = start;
	t.length = length;
	
	return t;
}


static token number() {
	const char *start = cur - 1;
	while (isdigit(peek())) advance();

	int value = atoi(start);
	return make_number_token(value, start, cur - start);
}



static token identifier() {
	const char *start = cur - 1;
	while (isalnum(peek()) || peek() == '_') advance();

	int len = cur - start;
	if (strncmp(start, "push", len) == 0 && len == 4) return make_token(tok_push, start, len);
	if (strncmp(start, "pop", len) == 0 && len == 3) return make_token(tok_pop, start, len);
	if (strncmp(start, "peek", len) == 0 && len == 4) return make_token(tok_peek, start, len);
	if (strncmp(start, "sanitize", len) == 0 && len == 8) return make_token(tok_sanitize, start, len);

	if (strncmp(start, "if", len) == 0 && len == 2) return make_token(tok_if, start, len);
	if (strncmp(start, "for", len) == 0 && len == 3) return make_token(tok_for, start, len);
	if (strncmp(start, "while", len) == 0 && len == 5) return make_token(tok_while, start, len);

	if (strncmp(start, "not", len) == 0 && len == 3) return make_token(tok_not, start, len);
	if (strncmp(start, "and", len) == 0 && len == 3) return make_token(tok_and, start, len);
	if (strncmp(start, "or", len) == 0 && len == 2) return make_token(tok_or, start, len);
	if (strncmp(start, "xor", len) == 0 && len == 3) return make_token(tok_xor, start, len);
	if (strncmp(start, "imply", len) == 0 && len == 5) return make_token(tok_imply, start, len);
	if (strncmp(start, "nimply", len) == 0 && len == 6) return make_token(tok_nimply, start, len);
	
	if (strncmp(start, "vpeek", len) == 0 && len == 5) return make_token(tok_vpeek, start, len);
	if (strncmp(start, "vssize", len) == 0 && len == 6) return make_token(tok_vssize, start, len);
	if (strncmp(start, "vempty", len) == 0 && len == 6) return make_token(tok_vempty, start, len);

	return make_token(tok_error, start, len);
}

token next_token() {
	skip_ws();
	if (*cur == '\0') {
		return make_token(tok_eof, cur, 0);
	}
	char c = advance();
	switch (c) {
		case '{': return make_token(tok_lbrace, cur-1, 1);
		case '}': return make_token(tok_rbrace, cur-1, 1);
		case '(': return make_token(tok_lparen, cur-1, 1);
		case ')': return make_token(tok_rparen, cur-1, 1);
		case '[': return make_token(tok_lbrack, cur-1, 1);
		case ']': return make_token(tok_rbrack, cur-1, 1);
		case ';': return make_token(tok_semicolon, cur-1, 1);

		case '+': return make_token(tok_plus, cur-1, 1);
		case '-': return make_token(tok_minus, cur-1, 1);
		case '*': return make_token(tok_star, cur-1, 1);
		case '/': return make_token(tok_slash, cur-1, 1);
		case '^': return make_token(tok_caret, cur-1, 1);

		case '<':
			if (match('=')) return make_token(tok_le, cur-2, 2);
			else if (match('>')) return make_token(tok_neq, cur-2, 2);
			else return make_token(tok_lt, cur-1, 1);

		case '>':
			if (match('=')) return make_token(tok_ge, cur-2, 2);
			else return make_token(tok_gt, cur-1, 1);

		default:
			if (isdigit(c)) return number();
			if (isalpha(c)) return identifier();

			return make_token(tok_error, cur-1, 1);
	}
}

void test_lexer() {
	const char *src =
		"push 10\n"
		"pop\n"
		"if (10 < 20) { peek; }\n"
		"for 5 { push 1; }\n"
		"sanitize;\n";

	init_lexer(src);

	for (;;) {
		token t = next_token();
		printf("token: %-12d  text: '%.*s'  value: %d\n",
			t.type,
			t.length,
			t.start,
			t.value
		);

		if (t.type == tok_eof) break;
	}
}