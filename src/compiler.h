#ifndef COMPILER_H
#define COMPILER_H

typedef enum 
{
    TOKEN_NUMBER,
    TOKEN_WORD,
    TOKEN_SYMBOL,
    TOKEN_END,
} TokenKind;

typedef struct Token Token; // 40 bytes
struct Token
{
    TokenKind kind; // 4 bytes
    char *start;    // 8 bytes
    int length;     // 4 bytes
    int value;      // 4 bytes, only for numbers
    int line;       // 4 bytes
    Token *next;     // 8 bytes
};

Token *lex(char *text);

#endif
