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
int push(Stack *stack, int value);
int pop(Stack *stack, int *outValue);
void freeStack(Stack *stack);
int peek(const Stack *stack, int *outValue);

#endif