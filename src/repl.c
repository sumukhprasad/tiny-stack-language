#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/repl.h"


#include "../include/lexer.h"
#include "../include/ast.h"
#include "../include/parser.h"
#include "../include/stack.h"
#include "../include/runtime.h"

char* concat(char* s1, char* s2) {
	const size_t l1 = strlen(s1);
	const size_t l2 = strlen(s2);
	
	char* result = malloc(l1+l2+1);
	
	memcpy(result, s1, l1);
	memcpy(result+l1, s2, l2+1);
	return result;
}

void initiate_repl() {
	char* s;
	char* prog = malloc(2048);
	while (1) {
		s = input();
		if (strcmp(s, "quit")==0) {free(prog); printf("Freed memory, exiting.\n"); break;}
		
		else if (strcmp(s, "run\n")==0) {
			init_lexer(prog);
			node *program = parse_program();

			stack_init();
			exec(program);
			
			free(prog);
			prog = malloc(2048);
			
			continue;
		}

		char* prog_c = concat(prog, s);
		strcpy(prog, prog_c);
		free(prog_c);
		
		printf("input: %s\n", s);
		printf("prog: %s\n", prog);
	}
}



char* input() {
	printf(">>> ");
	char* inp[1024];
	//scanf("%1023s", &inp);
	
	
	fgets(inp, 1023, stdin);
	
	return inp;
}