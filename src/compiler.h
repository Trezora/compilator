#ifndef COMPILER_H
#define COMPILER_H

enum
{
    INT_SIZE = 4,
    STACK_ALIGNMENT = 16,
};

typedef enum 
{
    TOKEN_NUMBER,
    TOKEN_WORD,
    TOKEN_SYMBOL,
    TOKEN_END,
} TokenKind;

typedef enum
{
    NODE_FUNCTION,
    NODE_BLOCK,
    NODE_RETURN,
    NODE_NUMBER,
    NODE_ADD,
    NODE_SUBTRACT,
    NODE_MULTIPLY,
    NODE_DIVIDE,
    NODE_REMAINDER,
    NODE_NEGATE,
    NODE_EQUAL,
    NODE_NOT_EQUAL,
    NODE_LESS,
    NODE_LESS_EQUAL,
    NODE_GREATER, 
    NODE_GREATER_EQUAL,
    NODE_NOT,
    NODE_AND,
    NODE_OR,
    NODE_DECLARE,
    NODE_ASSIGN,
    NODE_VARIABLE,
    NODE_IF,
    NODE_WHILE,
    NODE_DO_WHILE,
} NodeKind;

typedef struct Token Token;
struct Token
{
    TokenKind kind;
    char *start;    
    int length;         
    int value;      
    int line;       
    Token *next;
};

typedef struct Node Node;
struct Node
{
    NodeKind kind;
    Token *name;     
    int value;
    int offset;
    int stack_size;
    Node *child;
    Node *left;
    Node *right;
    Node *next_statement;
};

Token *lex(char *text);
Node *parse(Token *tokens);
void resolve(Node* function);
void generate(Node *node);

#endif
