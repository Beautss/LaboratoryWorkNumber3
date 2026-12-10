#include "mergeSort.h"
#include <stddef.h>

int splitStack(Stack *source, Stack *left, Stack *right)
{
    int turn = 0;
    int val = 0;

    if (source == NULL || left == NULL || right == NULL) {
        return MERGE_ERR_ARGS;
    }

    while (!isEmpty(source)) {
        pop(source, &val);
        if (turn == 0) {
            if (push(left, val) != STACK_SUCCESS) {
                freeStack(left);
                freeStack(right);
                return MERGE_ERR_MEM;
            }
            turn = 1;
        } else {
            if (push(right, val) != STACK_SUCCESS) {
                freeStack(left);
                freeStack(right);
                return MERGE_ERR_MEM;
            }
            turn = 0;
        }
    }

    return MERGE_SUCCESS;
}

int mergeStacks(Stack *left, Stack *right, Stack *dest)
{
    Stack temp;
    int valL = 0;
    int valR = 0;
    int val = 0;

    if (left == NULL || right == NULL || dest == NULL) {
        return MERGE_ERR_ARGS;
    }

    initStack(&temp);

    while (!isEmpty(left) && !isEmpty(right)) {
        peek(left, &valL);
        peek(right, &valR);

        if (valL <= valR) {
            pop(left, &valL);
            if (push(&temp, valL) != STACK_SUCCESS) {
                freeStack(&temp);
                freeStack(left);
                freeStack(right);
                return MERGE_ERR_MEM;
            }
        } else {
            pop(right, &valR);
            if (push(&temp, valR) != STACK_SUCCESS) {
                freeStack(&temp);
                freeStack(left);
                freeStack(right);
                return MERGE_ERR_MEM;
            }
        }
    }

    while (!isEmpty(left)) {
        pop(left, &val);
        if (push(&temp, val) != STACK_SUCCESS) {
            freeStack(&temp);
            freeStack(left);
            freeStack(right);
            return MERGE_ERR_MEM;
        }
    }

    while (!isEmpty(right)) {
        pop(right, &val);
        if (push(&temp, val) != STACK_SUCCESS) {
            freeStack(&temp);
            freeStack(left);
            freeStack(right);
            return MERGE_ERR_MEM;
        }
    }

    while (!isEmpty(&temp)) {
        pop(&temp, &val);
        if (push(dest, val) != STACK_SUCCESS) {
            freeStack(&temp);
            return MERGE_ERR_MEM;
        }
    }

    return MERGE_SUCCESS;
}

int mergeSortStack(Stack *stack)
{
    Stack left;
    Stack right;
    int first = 0;
    int status = MERGE_SUCCESS;

    if (stack == NULL) {
        return MERGE_ERR_ARGS;
    }

    if (isEmpty(stack)) {
        return MERGE_SUCCESS;
    }

    pop(stack, &first);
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
        freeStack(&left);
        freeStack(&right);
        return status;
    }

    status = mergeSortStack(&right);
    if (status != MERGE_SUCCESS) {
        freeStack(&left);
        freeStack(&right);
        return status;
    }

    status = mergeStacks(&left, &right, stack);
    return status;
}