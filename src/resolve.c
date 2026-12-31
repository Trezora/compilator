#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler.h"

typedef struct Variable Variable;
struct Variable
{
    Token *name;
    int offset;
    Variable *next;
};

static Variable *find_variable(Variable *variables, Token *name)
{
    for (Variable *variable = variables; variable != NULL; variable = variable->next)
    {
        int same_length = variable->name->length == name->length;
        if (same_length && strncmp(variable->name->start, name->start, name->length) == 0) 
            return variable;
    }
    fprintf(stderr, "line %d: unknown variable '%.*s'\n", name->line, name->length, name->start);
    exit(1);
}
static void add_variable(Node *node, Variable **variables, int *stack_size)
{
    Variable *variable = calloc(1, sizeof(Variable));
    if (variable == NULL)
    {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    *stack_size += INT_SIZE;
    variable->name = node->name;
    variable->offset = *stack_size;
    variable->next = *variables;
    *variables = variable;
    node->offset = variable->offset;
}

static void resolve_node(Node *node, Variable **variables, int *stack_size)
{
    if (node == NULL) return;
    if (node->kind == NODE_BLOCK)
    {
        Variable *outer = *variables;
        for (Node* statement = node->child; statement != NULL; statement = statement->next_statement)
            resolve_node(statement, variables, stack_size);
        *variables = outer;
        return;
    }
    resolve_node(node->child, variables, stack_size);
    resolve_node(node->left, variables, stack_size);
    resolve_node(node->right, variables, stack_size);
    if (node->kind == NODE_DECLARE) add_variable(node, variables, stack_size);
    if (node->kind == NODE_VARIABLE) node->offset = find_variable(*variables, node->name)->offset;
}

void resolve(Node *function)
{
    Variable *variables = NULL;
    int stack_size = 0;
    resolve_node(function->child, &variables, &stack_size);
    function->stack_size = (stack_size + STACK_ALIGNMENT - 1) / STACK_ALIGNMENT * STACK_ALIGNMENT;
}
