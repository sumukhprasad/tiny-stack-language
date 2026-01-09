#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/file.h"
#include "../include/lexer.h"
#include "../include/ast.h"
#include "../include/parser.h"
#include "../include/stack.h"
#include "../include/runtime.h"
#include "../include/repl.h"

int main(int argc, char **argv) {
	if (argc<2) { printf("not enough arguments\n"); exit(-1); }
	
	if (strcmp("--modetest", argv[1]) == 0) {
		test_lexer();
		exit(1);
	}
	
	if (strcmp("--repl", argv[1]) == 0) {
		printf("Tiny Stack Language, REPL Shell\n");
		printf("-------------------------------\n");
		
		initiate_repl();
		
		exit(1);
	}
	
	
	char *source = read_file(argv[1]);
	if (source==NULL) { printf("cannot find file with name %s, check if file exists\n", source); exit(-1); }
	
	init_lexer(source);
	node *program = parse_program();

	stack_init();
	exec(program);

	exit(0);
}