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

int push(Stack *stack, int value)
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
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size = stack->size + 1;

    return STACK_SUCCESS;
}

int pop(Stack *stack, int *outValue)
{
    Node *temp = NULL;

    if (stack == NULL || outValue == NULL) {
        return STACK_ERR_ARGS;
    }

    if (isEmpty(stack)) {
        return STACK_ERR_EMPTY;
    }

    temp = stack->top;
    *outValue = temp->data;
    stack->top = temp->next;
    stack->size = stack->size - 1;

    free(temp);
    return STACK_SUCCESS;
}

void freeStack(Stack *stack)
{
    int dummy = 0;

    if (stack == NULL) {
        return;
    }

    while (!isEmpty(stack)) {
        pop(stack, &dummy);
    }
}

int peek(const Stack *stack, int *outValue) 
{
    if (stack == NULL || outValue == NULL) 
    {
        return STACK_ERR_ARGS;
    }

    if (isEmpty(stack)) 
    {
        return STACK_ERR_EMPTY;
    }

    *outValue = stack->top->data;
    return STACK_SUCCESS;

}