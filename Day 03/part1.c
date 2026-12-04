#include <stdio.h>
#include <stdlib.h>

char* stringFromFile(char* filename, int* size) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    printf("Couldnt open the file");
    return NULL;}

  if (fseek(file, 0, SEEK_END) != 0) {
    printf("Couldnt get to the end of the file");
    fclose(file);
    return NULL;
  }

  *size = ftell(file);
  if (*size == -1) {
    printf("Couldnt get to the end of the file");
    fclose(file);
    return NULL;
  }

  rewind(file);
  char* buffer = malloc(*size);
  if (!buffer) {
    printf("Couldnt malloc");
    fclose(file);
    return NULL;
  }

  size_t bytes_read = fread(buffer, 1, *size, file);
  if (bytes_read != (size_t)*size) {
    printf("Couldnt read the file");
    free(buffer);
    fclose(file);
    return NULL;
  }

  fclose(file);
  return buffer;
}

int main() {
	int size;
	char* fileContent = stringFromFile("input.txt", &size);
	int side = 0;
	for (int i = 0; fileContent[i] != '\n'; i++) {
		side++;
	}
	char** array = malloc(side * sizeof(char*));

	for (int i = 0; i < side; i++) {
		array[i] = malloc (side * sizeof(char));
	}
	int index = 0;
	for (int i = 0; i < side; i++){
		for (int j = 0; j < side; j++){
			if (fileContent[index] == '\n'){
				index++;
			}

			if (index > size){
				break;
			}

			array[i][j] = fileContent[index];
			index++;
		}
	}

	int squares = 0;
	for (int i = 0; i < side; i++){
		for (int j = 0; j < side; j++){
			if (array[i][j] == '#'){
				int length = 1;
				for (;i+length < side; length++) {
					if (array[i+length][j] == '#') {
						if (j+length >= side) {
							break;
						}
						if (array[i][j+length] == '#' && array[i+length][j+length] == '#') {
							squares++;
						}
					}
				}
			}
		}
	}

	printf("Squares: %d\n", squares);

	free(fileContent);
	for (int i = 0; i < side; i++){
		free(array[i]);
	}
	free(array);

	return 0;
}
