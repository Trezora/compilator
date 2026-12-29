#ifndef COMPILER_H
#define COMPILER_H

typedef enum 
{
    TOKEN_NUMBER,
    TOKEN_WORD,
    TOKEN_SYMBOL,
    TOKEN_END,
} TokenKind;

typedef  enum
{
    NODE_FUNCTION,
    NODE_RETURN,
    NODE_NUMBER,
    NODE_ADD,
    NODE_SUBTRACT,
} NodeKind;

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

typedef struct Node Node;
struct Node
{
    NodeKind kind;
    Token *name;    // only for function
    int value;      // only for numbers
    Node *child;
    Node *left;
    Node *right;
};

Token *lex(char *text);
Node *parse(Token *tokens);
void generate(Node *node);

#endif
