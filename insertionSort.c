#include "insertionSort.h"
#include <stdlib.h>

int insertionSortStack(Stack *stack)
{
    Stack tempStack;
    int currVal = 0;
    int topVal = 0;
    
    if (stack == NULL) {
        return SORT_ERR_ARGS;
    }

    if (isEmpty(stack)) {
        return SORT_SUCCESS;
    }

    initStack(&tempStack);
    while(!isEmpty(stack)) 
    {
        pop(stack, &currVal);

        while (!isEmpty(&tempStack))
        {
            peek(&tempStack, &topVal);
            if (topVal > currVal) 
            {
                pop(&tempStack, &topVal);
                if (push(stack, topVal) != STACK_SUCCESS) 
                {
                    freeStack(&tempStack);
                    freeStack(stack);
                    return SORT_ERR_MEM;
                }
            }
            else   
            {
                break;
            }
        }

        if (push(&tempStack, currVal) != STACK_SUCCESS) 
        {
            freeStack(&tempStack);
            return SORT_ERR_MEM;
        }
    }

    while (!isEmpty(&tempStack)) 
    {
        pop(&tempStack, &topVal);
        if (push(stack, topVal) != STACK_SUCCESS) 
        {
            freeStack(&tempStack);
            return SORT_ERR_MEM;
        }   
    }

    return SORT_SUCCESS;
}