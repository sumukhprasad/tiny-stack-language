/*

Available tokens for TSL
========================

literal -- number
stack operations -- push, pop, peek, sanitize
relational operations -- <, >, ==, <>, <=, >=
logical operations -- not, and, or, xor, imply, nimply
arithmetic operators -- +, -, *, /, ^
control -- if, for, while
symbols -- lbrace, rbrace, lbrack, rbrack, lsquare, rsquare

*/
#pragma once

typedef enum {

	// number literal
	tok_number,

	// stack operations
	tok_push,
	tok_pop,
	tok_peek,
	tok_sanitize,

	// relational operations
	tok_lt,
	tok_gt,
	tok_eq,
	tok_neq,
	tok_le,
	tok_ge,

	// arithmetic operations
	tok_plus,
	tok_minus,
	tok_star,
	tok_slash,
	tok_caret,

	// logical operators
	tok_not,
	tok_and,
	tok_or,
	tok_xor,
	tok_imply,
	tok_nimply,
	tok_vssize,
	tok_vpeek,
	tok_vempty,

	// control
	tok_if,
	tok_for,
	tok_while,

	// {} [] () ;
	tok_lbrace,
	tok_rbrace,
	tok_lparen,
	tok_rparen,
	tok_lbrack,
	tok_rbrack,
	tok_semicolon,

	// misc
	tok_eof,
	tok_error
} token_type;

typedef struct {
	token_type type;
	int value; // only for tok_number,	
	const char *start;
	int length;
} token;


extern token next_token();
void init_lexer(const char *input);
token next_token();
void test_lexer();