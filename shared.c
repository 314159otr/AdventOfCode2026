#include <stdio.h>
#include <stdlib.h>

char * read_file(char* filename, size_t* len) {
	FILE* file = fopen(filename, "r");
	if (!file) {
		perror("File opening failed");
		return NULL;
	}

	if (fseek(file, 0, SEEK_END) != 0) {
		perror("File seek end failed");
		fclose(file);
		return NULL;
	}

	*len = ftell(file);
	if ((int)*len == -1) {
		perror("File telling failed");
		fclose(file);
		return NULL;
	}

	rewind(file);

	char* str = malloc((*len) + 1);
	if (!str) {
		perror("String allocation failed");
		fclose(file);
		return NULL;
	}

	size_t size = fread(str, sizeof(char), *len, file);
	if (size != *len) {
		perror("File reading failed");
		fclose(file);
		return NULL;
	}

	str[*len] = '\0';

	fclose(file);
	return str;
}
