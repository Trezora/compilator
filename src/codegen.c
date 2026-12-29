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
        case NODE_NEGATE:
            generate(node->child);
            printf("    neg w0, w0\n");
            break;
        case NODE_ADD:
        case NODE_SUBTRACT:
        case NODE_MULTIPLY:
        case NODE_DIVIDE:
        case NODE_REMAINDER:
            generate(node->left);
            printf("    str x0, [sp, #-16]!\n");
            generate(node->right);
            printf("    ldr x1, [sp], #16\n");
            if (node->kind == NODE_ADD) 
                printf("    add w0, w1, w0\n");
            else if (node->kind == NODE_SUBTRACT)
                printf("    sub w0, w1, w0\n");
            else if (node->kind == NODE_MULTIPLY)
                printf("    mul w0, w1, w0\n");
            else if (node->kind == NODE_DIVIDE)
                printf("    sdiv w0, w1, w0\n");
            else
            {
                printf("    sdiv w2, w1, w0\n");
                printf("    msub w0, w2, w0, w1\n");
            }
            break;
        break;
    }
}
