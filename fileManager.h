#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "stack.h"

#define FM_SUCCESS 0
#define FM_ERR_FILE 1
#define FM_ERR_MEM 2

int loadStackFromFile(const char *fileName, Stack *stack);
int runBenchmarkToCsv(const char *csvFileName);
int saveStackToFile(const char *fileName, const Stack *stack, const char *mode);
#endif