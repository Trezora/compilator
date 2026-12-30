#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "compiler.h"


static Token *new_token(TokenKind kind, char *start, int length, int line)
{
    Token *token = calloc(1, sizeof(Token));
    if (token == NULL)
    {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }

    token->kind = kind;
    token->start = start;
    token->length = length;
    token->line = line;

    return token;
}


Token *lex(char *text)
{
    Token head = {0};
    Token *last = &head;
    char *current_char_ptr = text;
    int line = 1;

    while (*current_char_ptr != '\0')
    {
        if (*current_char_ptr == '\n')
        {
            line++;
            current_char_ptr++;
            continue;
        }

        if (isspace((unsigned char)*current_char_ptr))
        {
            current_char_ptr++;
            continue;
        }

        char *start = current_char_ptr;
        TokenKind kind;
        if (isdigit((unsigned char)*current_char_ptr))
        {
            kind = TOKEN_NUMBER;
            while (isdigit((unsigned char)*current_char_ptr)) current_char_ptr++;
        } 
        else if ((isalpha((unsigned char)*current_char_ptr)) || *current_char_ptr == '_')
        {
            kind = TOKEN_WORD;
            while ((isalnum((unsigned char)*current_char_ptr)) || (*current_char_ptr == '_'))  current_char_ptr++;
        }
        else
        {
            kind = TOKEN_SYMBOL;
            char first = *current_char_ptr;
            current_char_ptr++;
            int ends_with_equal = (first == '<' || first == '>' || first == '!' || first == '=') && *current_char_ptr == '=';
            int is_doubled = (first == '&' || first == '|') && *current_char_ptr == first;
            if (ends_with_equal || is_doubled)
                current_char_ptr++;
        }

        last->next = new_token(kind, start, (int)(current_char_ptr - start), line);
        last = last->next;

        if (kind == TOKEN_NUMBER) last->value = atoi(start);
    }

    last->next = new_token(TOKEN_END, current_char_ptr, 0, line);

    return head.next;
}

