#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler.h"

static Token *current;

static int token_is(const char *text)
{
    return current->length == (int)strlen(text) && strncmp(current->start, text, current->length) == 0;
}

static void expect(const char *text)
{
    if (!token_is(text))
    {
        fprintf(stderr, "line %d: expected '%s'\n", current->line, text);
        exit(1);
    }
    current = current->next;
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

static Node *parse_number(void)
{
    if (current->kind != TOKEN_NUMBER)
    {
        fprintf(stderr, "line %d: expected a number\n", current->line);
        exit(1);
    }
    Node *node = new_node(NODE_NUMBER);
    node->value = current->value;
    current = current->next;
    return node;
}

static Node *parse_product(void)
{
    Node *result = parse_number();
    while (token_is("*") || token_is("/") || token_is("%"))
    {
        Node *node;
        if (token_is("*")) node = new_node(NODE_MULTIPLY);
        else if (token_is("/")) node = new_node(NODE_DIVIDE);
        else node = new_node(NODE_REMAINDER);
        current = current->next;
        node->left = result;
        node->right = parse_number();
        result = node;
    }
    return result;
}

static Node *parse_sum(void)
{
    Node *result = parse_product();
    while (token_is("+") || token_is("-"))
    {   
        Node *node;
        if (token_is("+")) node = new_node(NODE_ADD);
        else node = new_node(NODE_SUBTRACT);
        current = current->next;
        node->left = result;
        node->right = parse_product();
        result = node;
    }
    return result;
}

static Node *parse_return(void)
{
    expect("return");
    Node *node = new_node(NODE_RETURN);
    node->child = parse_sum();
    expect(";");
    return node;
}

static Node *parse_function(void)
{
    expect("int");
    if (current->kind != TOKEN_WORD) 
    {
        fprintf(stderr, "line %d: expected a word\n", current->line);
        exit(1);
    }
    Node *node = new_node(NODE_FUNCTION);
    node->name = current;
    current = current->next;
    expect("(");
    expect(")");
    expect("{");
    node->child = parse_return();
    expect("}");
    return node;
}

Node *parse(Token *tokens)
{
    current = tokens;
    Node *function = parse_function();
    if (current->kind != TOKEN_END)
    {
        fprintf(stderr, "line %d: unexpected text after the function\n", current->line);
        exit(1);
    }
    return function;
}







