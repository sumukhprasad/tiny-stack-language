#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/file.h"
#include "../include/lexer.h"

int main(int argc, char **argv) {
	if (argc<2) { printf("not enough arguments\n"); exit(-1); }
	
	if (strcmp("--modetest", argv[1]) == 0) {
		test_lexer();
		exit(1);
	}
	
	
	char *source = read_file(argv[1]);
	if (source==NULL) { exit(-1); }

	exit(0);
}