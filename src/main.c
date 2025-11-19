#include <stdio.h>
#include <stdlib.h>

#include "../include/file.h"


int main(int argc, char **argv) {
	if (argc<2) { printf("not enough arguments\n"); exit(-1); }
	
	char *source = read_file(argv[1]);
	if (source==NULL) { exit(-1); }
	
	
	printf("hello, world!\n");
}