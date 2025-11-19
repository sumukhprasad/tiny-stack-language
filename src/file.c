#include <stdio.h>
#include <stdlib.h>

char *read_file(const char *filename) {
	FILE *f = fopen(filename, "rb");
	if (!f) {
		perror("file open fail");
		return NULL;
	}

	fseek(f, 0, SEEK_END);
	long size = ftell(f);
	rewind(f);

	char *buffer = malloc(size + 1);
	if (!buffer) {
		perror("malloc fail");
		fclose(f);
		return NULL;
	}

	size_t read = fread(buffer, 1, size, f);
	buffer[read] = '\0';  // null terminate

	fclose(f);
	return buffer;
}