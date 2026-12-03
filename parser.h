#define PARSER_H

#include "stack.h"

#define PARSE_OK 0
#define PARSE_EMPTY 1
#define PARSE_BAD_FORMAT 2
#define PARSE_OVERFLOW 3
#define PARSE_MEM_ERR 4

int parseNumbersToStack(const char *line, Stack *stack);