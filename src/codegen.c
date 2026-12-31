#include <stdio.h>
#include "compiler.h"

static void generate_node(Node *node, int *label_count)
{
    switch (node->kind)
    {
        case NODE_FUNCTION:
            printf("    .global _%.*s\n", node->name->length, node->name->start);
            printf("    .p2align 2\n");
            printf("_%.*s:\n", node->name->length, node->name->start);
            printf("    stp x29, x30, [sp, #-%d]!\n", STACK_ALIGNMENT);
            printf("    mov x29, sp\n");
            printf("    sub sp, sp, #%d\n", node->stack_size);
            generate_node(node->child, label_count);
            break;
        case NODE_BLOCK:
            for (Node *statement = node->child; statement != NULL; statement = statement->next_statement)
                generate_node(statement, label_count);
            break;
        case NODE_RETURN:
            generate_node(node->child, label_count);
            printf("    mov sp, x29\n");
            printf("    ldp x29, x30, [sp], #%d\n", STACK_ALIGNMENT);
            printf("    ret\n");
            break;
        case NODE_DECLARE:
            if (node->child == NULL) break;
            generate_node(node->child, label_count);
            printf("    sub x1, x29, #%d\n", node->offset);
            printf("    str w0, [x1]\n");
            break;
        case NODE_ASSIGN:
            generate_node(node->right, label_count);
            printf("    sub x1, x29, #%d\n", node->left->offset);
            printf("    str w0, [x1]\n");
            break;
        case NODE_VARIABLE:
            printf("    sub x1, x29, #%d\n", node->offset);
            printf("    ldr w0, [x1]\n");
            break;
        case NODE_IF:
        {
            int label = ++(*label_count);
            generate_node(node->child, label_count);
            printf("    cbz w0, Lelse%d\n", label);
            generate_node(node->left, label_count);
            printf("    b Lend%d\n", label);
            printf("Lelse%d:\n", label);
            if (node->right != NULL) generate_node(node->right, label_count);
            printf("Lend%d:\n", label);
            break;
        }
        case NODE_WHILE:
        {
            int label = ++(*label_count);
            printf("Lbegin%d:\n", label);
            generate_node(node->child, label_count);
            printf("    cbz w0, Lend%d\n", label);
            generate_node(node->left, label_count);
            if (node->right != NULL) generate_node(node->right, label_count);
            printf("    b Lbegin%d\n", label);
            printf("Lend%d:\n", label);
            break;
        }
        case NODE_DO_WHILE:
        {
            int label = ++(*label_count);
            printf("Lbegin%d:\n", label);
            generate_node(node->left, label_count);
            generate_node(node->child, label_count);
            printf("    cbnz w0, Lbegin%d\n", label);
            break;
        }
        case NODE_NUMBER:
            printf("    mov w0, #%d\n", node->value);
            break;
        case NODE_NEGATE:
            generate_node(node->child, label_count);
            printf("    neg w0, w0\n");
            break;
        case NODE_NOT:
            generate_node(node->child, label_count);
            printf("    cmp w0, #0\n");
            printf("    cset w0, eq\n");
            break;
        case NODE_AND:
        case NODE_OR:
        {
            int label = ++(*label_count);
            generate_node(node->left, label_count);
            printf("    cmp w0, #0\n");
            printf("    cset w0, ne\n");
            if (node->kind == NODE_AND)
                printf("    cbz w0, L%d\n", label);
            else
                printf("    cbnz w0, L%d\n", label);
            generate_node(node->right, label_count);
            printf("    cmp w0, #0\n");
            printf("    cset w0, ne\n");
            printf("L%d:\n", label);
            break;
        }
        case NODE_ADD:
        case NODE_SUBTRACT:
        case NODE_MULTIPLY:
        case NODE_DIVIDE:
        case NODE_REMAINDER:
        case NODE_EQUAL:
        case NODE_NOT_EQUAL:
        case NODE_LESS:
        case NODE_LESS_EQUAL:
        case NODE_GREATER:
        case NODE_GREATER_EQUAL:
            generate_node(node->left, label_count);
            printf("    str x0, [sp, #-%d]!\n", STACK_ALIGNMENT);
            generate_node(node->right, label_count);
            printf("    ldr x1, [sp], #%d\n", STACK_ALIGNMENT);
            if (node->kind == NODE_ADD)
                printf("    add w0, w1, w0\n");
            else if (node->kind == NODE_SUBTRACT)
                printf("    sub w0, w1, w0\n");
            else if (node->kind == NODE_MULTIPLY)
                printf("    mul w0, w1, w0\n");
            else if (node->kind == NODE_DIVIDE)
                printf("    sdiv w0, w1, w0\n");
            else if (node->kind == NODE_REMAINDER)
            {
                printf("    sdiv w2, w1, w0\n");
                printf("    msub w0, w2, w0, w1\n");
            }
            else
            {
                printf("    cmp w1, w0\n");
                if (node->kind == NODE_EQUAL)
                    printf("    cset w0, eq\n");
                else if (node->kind == NODE_NOT_EQUAL)
                    printf("    cset w0, ne\n");
                else if (node->kind == NODE_LESS)
                    printf("    cset w0, lt\n");
                else if (node->kind == NODE_LESS_EQUAL)
                    printf("    cset w0, le\n");
                else if (node->kind == NODE_GREATER)
                    printf("    cset w0, gt\n");
                else
                    printf("    cset w0, ge\n");
            }
            break;
    }
}

void generate(Node *node)
{
    int label_count = 0;
    generate_node(node, &label_count);
}
