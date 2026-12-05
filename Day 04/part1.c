#include <stdio.h>
#include <stdlib.h>
int checkPattern(char* string, char** pattern, int pattern_length) {
    if (pattern_length == 0) return 0;

    char* pattern_copy = malloc((pattern_length+1) * sizeof(char));
    if (!pattern_copy) return 0;

    for (int i = 0; i <  pattern_length; i++) {
        pattern_copy[i] = (*pattern)[i];
    }
    pattern_copy[pattern_length] = '\0';

    for (int i = 0; string[i] != '\0'; i++) {
        if (string[i] != pattern_copy[i%pattern_length])
        {
            if (string[i] == '?') {continue;}
            if (pattern_copy[i%pattern_length] == '?')
            {
                pattern_copy[i%pattern_length] = string[i];
                continue;
            }
            free(pattern_copy);
            return 0;
        }
    }
    free(*pattern);
    *pattern = pattern_copy;
    return 1;
}

int calculatePattern(char* barcode) {
    int input_length = 0;
    for (int i = 0; barcode[i] != '\0'; i++) {
        input_length++;
    }

    char* pattern = calloc(input_length + 1, sizeof(char));

    int pattern_length = 0;
    for (int i = 0; barcode[i] != '\0'; i++) {
        if (checkPattern(barcode, &pattern, pattern_length) == 1) { 
            break;
        }
        pattern[pattern_length] = barcode[i];
        pattern_length++;
    }

    free(pattern);
    return pattern_length;
}
char *stringFromFile(char* filename, int* fileSize)
{
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Couldnt open the file");
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        printf("Couldnt get to the end of the file");
        fclose(file);
        return NULL;
    }

    *fileSize = ftell(file);
    if (*fileSize == -1) {
        printf("Couldnt get to the end of the file");
        fclose(file);
        return NULL;
    }

    rewind(file);
    char *buffer = malloc(*fileSize + 1); // +1 for '\0'
    if (!buffer) {
        printf("Couldnt malloc");
        fclose(file);
        return NULL;
    }

    size_t bytes_read = fread(buffer, 1, *fileSize, file);
    if (bytes_read != (size_t)*fileSize) {
        printf("Couldnt read the file");
        free(buffer);
        fclose(file);
        return NULL;
    }

    fclose(file);
    buffer[*fileSize] = '\0';
    (*fileSize)++;
    return buffer;
}

int main()
{
    int fileSize = 0;
    char* fileContent = stringFromFile("input.txt", &fileSize);
    if (!fileContent) {return 1;}

    int instructions = 0;
    int len = 0;
    for (int i = 0; i < fileSize; i++) {
        if (fileContent[i] == '\n' || fileContent[i] == '\0') {
            fileContent[i] = '\0';
            instructions += calculatePattern(fileContent+i-len);
            len = -1;
        }
        len++;
    }

    printf("%d\n", instructions);
    free(fileContent);
    return 0;
}