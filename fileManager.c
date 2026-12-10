#include "filemanager.h"
#include "generateNumbers.h"
#include "insertionSort.h"
#include "mergeSort.h"
#include <stdio.h>
#include <time.h>

int loadStackFromFile(const char *fileName, Stack *stack)
{
    FILE *file = fopen(fileName, "r");
    int val = 0;

    if (file == NULL) {
        return FM_ERR_FILE;
    }

    while (fscanf(file, "%d", &val) == 1) {
        if (push(stack, val) != STACK_SUCCESS) {
            fclose(file);
            freeStack(stack);
            return FM_ERR_MEM;
        }
    }

    fclose(file);
    return FM_SUCCESS;
}

int runBenchmarkToCsv(const char *csvFileName)
{
}