#include <stdio.h>
#include <stdlib.h>

int getValue(char c) {
  switch(c) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
  }
  return -1;
}
int main() {
  FILE* file = fopen("input.txt", "r");
  if (file == NULL) {
    printf("Couldnt open the file");
    return 1;
  }

  if (fseek(file, 0, SEEK_END) != 0) {
    printf("Couldnt get to the end of the file");
    fclose(file);
    return 1;
  }

  int size = ftell(file);
  if (size == -1) {
    printf("Couldnt get to the end of the file");
    fclose(file);
    return 1;
  }

  rewind(file);
  char* buffer = malloc(size);
  if (!buffer) {
    printf("Couldnt malloc");
    fclose(file);
    return 1;
  }

  size_t bytes_read = fread(buffer, 1, size, file);
  if (bytes_read != (size_t)size) {
    printf("Couldnt read the file");
    free(buffer);
    fclose(file);
    return 1;
  }

  fclose(file);

  int origin = 0;
  int destin = 0;
  int distance = 0;

  for (int i = 0; buffer[i] != '\n'; i++) {
    origin = destin;
    destin = getValue(buffer[i]);
    int diff = destin - origin;
    if (diff <= 0) {
      diff = 6 + diff;
    }
    distance += diff;
  }

  free(buffer);
  printf("%d\n", distance);
  return 0;
}
