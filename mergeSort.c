#include "mergeSort.h"
#include <stddef.h>

int splitStack(Stack *source, Stack *left, Stack *right)
{
    int turn = 0;
    Node *node = NULL;

    if (source == NULL || left == NULL || right == NULL) {
        return MERGE_ERR_ARGS;
    }

    while (!isEmpty(source)) {
        node = pop(source);
        if (turn == 0) {
            push(left, node);
            turn = 1;
        } else {
            push(right, node);
            turn = 0;
        }
    }

    return MERGE_SUCCESS;
}

int mergeStacks(Stack *left, Stack *right, Stack *dest)
{
    Stack temp;
    Node *nodeL = NULL;
    Node *nodeR = NULL;

    if (left == NULL || right == NULL || dest == NULL) {
        return MERGE_ERR_ARGS;
    }

    initStack(&temp);

    while (!isEmpty(left) && !isEmpty(right)) {
        nodeL = peek(left);
        nodeR = peek(right);

        if (nodeL->data <= nodeR->data) {
            push(&temp, pop(left));
        } else {
            push(&temp, pop(right));
        }
    }

    while (!isEmpty(left)) {
        push(&temp, pop(left));
    }

    while (!isEmpty(right)) {
        push(&temp, pop(right));
    }

    while (!isEmpty(&temp)) {
        push(dest, pop(&temp));
    }

    return MERGE_SUCCESS;
}

int mergeSortStack(Stack *stack)
{
    Stack left;
    Stack right;
    Node *first = NULL;
    int status = MERGE_SUCCESS;

    if (stack == NULL) {
        return MERGE_ERR_ARGS;
    }

    if (isEmpty(stack)) {
        return MERGE_SUCCESS;
    }

    first = pop(stack);
    if (isEmpty(stack)) {
        push(stack, first);
        return MERGE_SUCCESS;
    }
    push(stack, first);

    initStack(&left);
    initStack(&right);

    status = splitStack(stack, &left, &right);
    if (status != MERGE_SUCCESS) {
        return status;
    }

    status = mergeSortStack(&left);
    if (status != MERGE_SUCCESS) {
        return status;
    }

    status = mergeSortStack(&right);
    if (status != MERGE_SUCCESS) {
        return status;
    }

    return mergeStacks(&left, &right, stack);
}