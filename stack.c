#include "stack.h"
#include <stdlib.h>

void initStack(Stack *stack)
{
    if (stack == NULL) {
        return;
    }

    stack->top = NULL;
    stack->size = 0;
}

int isEmpty(const Stack *stack)
{
    if (stack == NULL || stack->top == NULL) {
        return 1;
    }

    return 0;
}

int push(Stack *stack, Node *node)
{
    if (stack == NULL || node == NULL) {
        return STACK_ERR_ARGS;
    }

    node->next = stack->top;
    stack->top = node;
    stack->size = stack->size + 1;

    return STACK_SUCCESS;
}

Node *pop(Stack *stack)
{
    Node *temp = NULL;

    if (stack == NULL || isEmpty(stack)) {
        return NULL;
    }

    temp = stack->top;
    stack->top = temp->next;
    temp->next = NULL;
    stack->size = stack->size - 1;
    return temp;
}

void freeStack(Stack *stack)
{
    Node *node = NULL;

    if (stack == NULL) {
        return;
    }

    while (!isEmpty(stack)) {
        node = pop(stack);
        free(node);
    }
}

Node *peek(const Stack *stack) 
{
    if (stack == NULL || isEmpty(stack)) {
        return NULL;
    }

    return stack->top;
}

int pushValue(Stack *stack, int value)
{
    Node *newNode = NULL;

    if (stack == NULL) {
        return STACK_ERR_ARGS;
    }

    newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        return STACK_ERR_MEM;
    }

    newNode->data = value;
    newNode->next = NULL;
    return push(stack, newNode);
}