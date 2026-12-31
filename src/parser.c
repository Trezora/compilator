#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler.h"

static Node *parse_expression(Token **tok);
static Node *parse_block(Token **tok);
static Node *parse_statement(Token **tok);

static int token_is(Token *tok, const char *text)
{
    return tok->length == (int)strlen(text) && strncmp(tok->start, text, tok->length) == 0;
}

static void expect(Token **tok, const char *text)
{
    if (!token_is(*tok, text))
    {
        fprintf(stderr, "line %d: expected '%s'\n", (*tok)->line, text);
        exit(1);
    }
    *tok = (*tok)->next;
}

static Node *new_node(NodeKind kind)
{
    Node *node = calloc(1, sizeof(Node));
    if (node == NULL)
    {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    node->kind = kind;
    return node;
}

static Node *parse_number(Token **tok)
{
    if ((*tok)->kind != TOKEN_NUMBER)
    {
        fprintf(stderr, "line %d: expected a number\n", (*tok)->line);
        exit(1);
    }
    Node *node = new_node(NODE_NUMBER);
    node->value = (*tok)->value;
    *tok = (*tok)->next;
    return node;
}

static Node *parse_variable(Token **tok)
{
    Node *node = new_node(NODE_VARIABLE);
    node->name = *tok;
    *tok = (*tok)->next;
    return node;
}

static Node *parse_unary(Token **tok)
{
    if (token_is(*tok, "-"))
    {
        *tok = (*tok)->next;
        Node *node = new_node(NODE_NEGATE);
        node->child = parse_unary(tok);
        return node;
    }
    if (token_is(*tok, "!") )
    {
        *tok = (*tok)->next;
        Node *node = new_node(NODE_NOT);
        node->child = parse_unary(tok);
        return node;
    }
    if (token_is(*tok, "("))
    {
        *tok = (*tok)->next;
        Node *node = parse_expression(tok);
        expect(tok, ")");
        return node;
    }
    if ((*tok)->kind == TOKEN_WORD) return parse_variable(tok);
    return parse_number(tok);
}

static Node *parse_product(Token **tok)
{
    Node *result = parse_unary(tok);
    while (token_is(*tok, "*") || token_is(*tok, "/") || token_is(*tok, "%"))
    {
        Node *node;
        if (token_is(*tok, "*")) node = new_node(NODE_MULTIPLY);
        else if (token_is(*tok, "/")) node = new_node(NODE_DIVIDE);
        else node = new_node(NODE_REMAINDER);
        *tok = (*tok)->next;
        node->left = result;
        node->right = parse_unary(tok);
        result = node;
    }
    return result;
}

static Node *parse_sum(Token **tok)
{
    Node *result = parse_product(tok);
    while (token_is(*tok, "+") || token_is(*tok, "-"))
    {   
        Node *node;
        if (token_is(*tok, "+")) node = new_node(NODE_ADD);
        else node = new_node(NODE_SUBTRACT);
        *tok = (*tok)->next;
        node->left = result;
        node->right = parse_product(tok);
        result = node;
    }
    return result;
}

static Node *parse_comparison(Token **tok)
{
    Node *result = parse_sum(tok);
    while (token_is(*tok, "<") || token_is(*tok, "<=") || token_is(*tok, ">") || token_is(*tok, ">="))
    {
        Node *node;
        if (token_is(*tok, "<")) node = new_node(NODE_LESS);
        else if (token_is(*tok, "<=")) node = new_node(NODE_LESS_EQUAL);
        else if (token_is(*tok, ">")) node = new_node(NODE_GREATER);
        else node = new_node(NODE_GREATER_EQUAL);
        *tok = (*tok)->next;
        node->left = result;
        node->right = parse_sum(tok);
        result = node;
    }
    return result;
}

static Node *parse_equality(Token **tok)
{
    Node *result = parse_comparison(tok);
    while (token_is(*tok, "!=") || token_is(*tok, "=="))
    {
        Node *node;
        if (token_is(*tok, "!=")) node = new_node(NODE_NOT_EQUAL);
        else node = new_node(NODE_EQUAL);
        *tok = (*tok)->next;
        node->left = result;
        node->right = parse_comparison(tok);
        result = node;
    }
    return result;
}

static Node *parse_and(Token **tok)
{
    Node *result = parse_equality(tok);
    while (token_is(*tok, "&&"))
    {
        Node *node = new_node(NODE_AND);
        *tok = (*tok)->next;
        node->left = result;
        node->right = parse_equality(tok);
        result = node;
    }
    return result;
}

static Node *parse_or(Token **tok)
{
    Node *result = parse_and(tok);
    while (token_is(*tok, "||"))
    {
        Node *node = new_node(NODE_OR);
        *tok = (*tok)->next;
        node->left = result;
        node->right = parse_and(tok);
        result = node;
    }
    return result;
}

static Node *parse_assign(Token **tok)
{
    Node *left = parse_or(tok);
    if (!token_is(*tok, "=")) return left;
    if (left->kind != NODE_VARIABLE)
    {
        fprintf(stderr, "line %d: cannot assign to this\n", (*tok)->line);
        exit(1);
    }
    *tok = (*tok)->next;
    Node *node = new_node(NODE_ASSIGN);
    node->left = left;
    node->right = parse_assign(tok);
    return node;
}

static Node *parse_expression(Token **tok)
{
    return parse_assign(tok);
}

static Node *parse_return(Token **tok)
{
    expect(tok, "return");
    Node *node = new_node(NODE_RETURN);
    node->child = parse_expression(tok);
    expect(tok, ";");
    return node;
}

static Node *parse_declare(Token **tok)
{
    expect(tok, "int");
    if ((*tok)->kind != TOKEN_WORD)
    {
        fprintf(stderr, "line %d: expected a variable name\n", (*tok)->line);
        exit(1);
    }
    Node *node = new_node(NODE_DECLARE);
    node->name = *tok;
    *tok = (*tok)->next;
    if (token_is(*tok, "="))
    {
        *tok = (*tok)->next;
        node->child = parse_expression(tok);
    }
    expect(tok, ";");
    return node;
}

static Node *parse_if(Token **tok)
{
    Node *node = new_node(NODE_IF);
    expect(tok, "if");
    expect(tok, "(");
    node->child = parse_expression(tok);
    expect(tok, ")");
    node->left = parse_statement(tok);
    if (token_is(*tok, "else"))
    {   
        *tok = (*tok)->next;
        node->right = parse_statement(tok);
    }
    return node;
}

static Node *parse_while(Token **tok)
{
    Node *node = new_node(NODE_WHILE);
    expect(tok, "while");
    expect(tok, "(");
    node->child = parse_expression(tok);
    expect(tok, ")");
    node->left = parse_statement(tok);
    return node;
}


static Node *parse_do_while(Token **tok)
{
    Node *node = new_node(NODE_DO_WHILE);
    expect(tok, "do");
    node->left = parse_statement(tok);
    expect(tok, "while");
    expect(tok, "(");
    node->child = parse_expression(tok);
    expect(tok, ")");
    expect(tok, ";");
    return node;
}

static Node *parse_for(Token **tok)
{
    Node *block = new_node(NODE_BLOCK);
    Node *loop = new_node(NODE_WHILE);
    expect(tok, "for");
    expect(tok, "(");

    int has_start = !token_is(*tok, ";");
    if (has_start)
    {
        block->child = parse_statement(tok);   
        block->child->next_statement = loop;
    }
    else
    {
        expect(tok, ";");
        block->child = loop;
    }

    int has_condition = !token_is(*tok, ";");
    if (has_condition)
    {
        loop->child = parse_expression(tok);
    }
    else
    {
        loop->child = new_node(NODE_NUMBER);
        loop->child->value = 1;                 
    }
    expect(tok, ";");

    int has_step = !token_is(*tok, ")");
    if (has_step) loop->right = parse_expression(tok);
    expect(tok, ")");

    loop->left = parse_statement(tok);
    return block;
}

static Node *parse_statement(Token **tok)
{
    if (token_is(*tok, "return")) return parse_return(tok);
    if (token_is(*tok, "{")) return parse_block(tok);
    if (token_is(*tok, "int")) return parse_declare(tok);
    if (token_is(*tok, "if")) return parse_if(tok);
    if (token_is(*tok, "while")) return parse_while(tok);
    if (token_is(*tok, "do")) return parse_do_while(tok);
    if (token_is(*tok, "for")) return parse_for(tok);
    Node *node = parse_expression(tok);
    expect(tok, ";");
    return node;
}

static Node *parse_block(Token **tok)
{
    expect(tok, "{");
    Node head = {0};
    Node *last = &head;
    while (!token_is(*tok, "}"))
    {
        last->next_statement = parse_statement(tok);
        last = last->next_statement;
    }
    expect(tok, "}");
    Node *node = new_node(NODE_BLOCK);
    node->child = head.next_statement;
    return node;
}

static Node *parse_function(Token **tok)
{
    expect(tok, "int");
    if ((*tok)->kind != TOKEN_WORD) 
    {
        fprintf(stderr, "line %d: expected a word\n", (*tok)->line);
        exit(1);
    }
    Node *node = new_node(NODE_FUNCTION);
    node->name = *tok;
    *tok = (*tok)->next;
    expect(tok, "(");
    expect(tok, ")");
    node->child = parse_block(tok);
    return node;
}

Node *parse(Token *tokens)
{
    Token *tok = tokens;
    Node *function = parse_function(&tok);
    if (tok->kind != TOKEN_END)
    {
        fprintf(stderr, "line %d: unexpected text after the function\n", tok->line);
        exit(1);
    }
    return function;
}
