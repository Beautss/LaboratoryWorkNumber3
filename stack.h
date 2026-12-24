#ifndef STACK_H
#define STACK_H

#define STACK_SUCCESS 0
#define STACK_ERR_MEM 1
#define STACK_ERR_EMPTY 2
#define STACK_ERR_ARGS 3

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
    int size;
} Stack;

void initStack(Stack *stack);
int isEmpty(const Stack *stack);
int push(Stack *stack, Node *node);
int pushValue(Stack *stack, int value);
Node *pop(Stack *stack);
Node *peek(const Stack *stack);
void freeStack(Stack *stack);

#endif