#include <stdio.h>
#include "compiler.h"

void generate(Node *node)
{
    switch (node->kind)
    {
        case NODE_FUNCTION:
            printf("    .global _%.*s\n", node->name->length, node->name->start);
            printf("    .p2align 2\n");
            printf("_%.*s:\n", node->name->length, node->name->start);
            generate(node->child);
            break;    
        case NODE_RETURN:
            generate(node->child);
            printf("    ret\n");
            break;
        case NODE_NUMBER:
            printf("    mov w0, #%d\n", node->value);
            break;
    }
}
