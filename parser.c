#include "parser.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

int parseNumbersToStack(const char *line, Stack *stack)
{
    const char *curr = line;
    char *endPtr = NULL;
    long val = 0;
    int count = 0;

    if (line == NULL || stack == NULL) {
        return PARSE_BAD_FORMAT;
    }

    while (*curr != '\0') {
        while (isspace((unsigned char)*curr)) {
            curr = curr + 1;
        }

        if (*curr == '\0') {
            break;
        }

        errno = 0;
        val = strtol(curr, &endPtr, 10);

        if (endPtr == curr) {
            freeStack(stack);
            return PARSE_BAD_FORMAT;
        }

        if (*endPtr != '\0' && !isspace((unsigned char)*endPtr)) {
            freeStack(stack);
            return PARSE_BAD_FORMAT;
        }

        if (errno == ERANGE || val < INT_MIN || val > INT_MAX) {
            freeStack(stack);
            return PARSE_OVERFLOW;
        }

        if (pushValue(stack, (int)val) != STACK_SUCCESS) {
            freeStack(stack);
            return PARSE_MEM_ERR;
        }

        count = count + 1;
        curr = endPtr;
    }

    if (count == 0) {
        return PARSE_EMPTY;
    }

    return PARSE_OK;
}