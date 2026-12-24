#include "insertionSort.h"
#include <stdlib.h>

int insertionSortStack(Stack *stack)
{
    Stack tempStack;
    Node *currNode = NULL;
    Node *topNode = NULL;
    
    if (stack == NULL) {
        return SORT_ERR_ARGS;
    }

    if (isEmpty(stack)) {
        return SORT_SUCCESS;
    }

    initStack(&tempStack);

    while(!isEmpty(stack)) 
    {
        currNode = pop(stack);

        while (!isEmpty(&tempStack)) {
            topNode = peek(&tempStack);
            if (topNode->data > currNode->data) {
                push(stack, pop(&tempStack));
            } else {
                break;
            }
        }

        push(&tempStack, currNode);
    }

    while (!isEmpty(&tempStack)) {
        push(stack, pop(&tempStack));
    }

    return SORT_SUCCESS;
}