#include <stdio.h>
#include <stdlib.h>

char *read_file(const char *path)
{
    // 1. open the file for reading
    FILE *fptr;
    fptr = fopen(path, "r");
    // 2. if it did not open, print an erro and exit()
    if (fptr == NULL) 
    {
        fprintf(stderr, "Error opening file.\n");
        exit(1);
    }
    // 3. find out how many bytes it has
    fseek(fptr, 0, SEEK_END);
    long file_size = ftell(fptr);
    rewind(fptr);
    if (file_size < 0)
    {
        fprintf(stderr, "Cannot read the size of %s\n", path);
        exit(1);
    }
    // 4. reserve memory for that many bytes, plus 1
    void* buffer = malloc(file_size + 1);
    if (buffer == NULL)
    {
        fprintf(stderr, "Failled to allocate memory\n");
        fclose(fptr);
        exit(1);
    }
    // 5. read the file into that memory
    size_t bytes_read = fread(buffer, 1, (size_t)file_size, fptr);
    if (bytes_read != (size_t)file_size)
    {
        fprintf(stderr, "Failed to read entire file\n");
        free(buffer);
        fclose(fptr);
        exit(1);
    }
    // 6. put '\0' after the last character 
    ((char*)buffer)[bytes_read] = '\0';
    // 7. close the file and return memory
    fclose(fptr);
    return (char*)buffer;
}

int main(int argc, char **argv) 
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <file.c>\n", argv[0]);
        return 1;
    }
    char *text = read_file(argv[1]);
    printf("%s", text);
    free(text);
    return 0;
}
