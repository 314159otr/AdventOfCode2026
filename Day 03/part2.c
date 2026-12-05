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
	for (int x1 = 0; x1 < side; x1++){
		for (int y1 = 0; y1 < side; y1++){
			if (array[x1][y1] == '#'){
				for (int x2 = x1 + 1; x2 < side; x2++) {
					if (array[x2][y1] == '#') {
						int y2 = y1 + (x2 - x1);
						if (y2 >= side) {
							break;
						}
						if (array[x1][y2] == '#' && array[x2][y2] == '#') {
							squares++;
						}
					}
				}
				for (int x2 = x1 + 1; x2 < side; x2++) {
					for (int y2 = y1 + 1; y2 < side; y2++) {
						if (array[x2][y2] == '#') {
							int x3 = x1 + (y2 - y1);
							int y3 = y1 + (x1 - x2);

							if (y3 < 0 || x3 >= side) {
								break;
							}

							if (array[x3][y3] == '#') {
								int x4 = x2 + (x3 - x1);
								int y4 = y3 + (y2 - y1);

								if (x4 >= side) {
									break;
								}
								if (array[x4][y4] == '#') {
									squares++;
								}
							}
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
