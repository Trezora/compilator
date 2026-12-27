#include <stdio.h>
#include <stdlib.h>

#include "compiler.h"

char *read_file(const char *path)
{
    FILE *fptr;
    fptr = fopen(path, "r");
    if (fptr == NULL) 
    {
        fprintf(stderr, "Error opening file.\n");
        exit(1);
    }

    fseek(fptr, 0, SEEK_END);
    long file_size = ftell(fptr);
    rewind(fptr);

    if (file_size < 0)
    {
        fprintf(stderr, "Cannot read the size of %s\n", path);
        exit(1);
    }

    void* buffer = malloc(file_size + 1);
    if (buffer == NULL)
    {
        fprintf(stderr, "Failled to allocate memory\n");
        fclose(fptr);
        exit(1);
    }

    size_t bytes_read = fread(buffer, 1, (size_t)file_size, fptr);
    if (bytes_read != (size_t)file_size)
    {
        fprintf(stderr, "Failed to read entire file\n");
        free(buffer);
        fclose(fptr);
        exit(1);
    }

    ((char*)buffer)[bytes_read] = '\0';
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
    //for (Token *t = lex(text); t->kind != TOKEN_END; t = t->next)
    //{
    //    printf("line %d: kind %d  %.*s\n", t->line, t->kind, t->length, t->start);
    //}
    Token *tokens = lex(text);
    Node *function = parse(tokens);
    Node *ret = function->child;
    Node *number = ret->child;

    printf("function %.*s\n", function->name->length, function->name->start);
    printf("  return\n");
    printf("    number %d\n", number->value);


    free(text);
    return 0;
}
