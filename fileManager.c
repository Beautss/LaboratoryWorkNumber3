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
        if (pushValue(stack, val) != STACK_SUCCESS) {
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
    const char *files[5] = {
        "test100.txt", "test1000.txt", "test5000.txt",
        "test10000.txt", "test50000.txt"
    };
    const int sizes[5] = {100, 1000, 5000, 10000, 50000};
    FILE *csv = NULL;
    Stack st;
    clock_t t0 = 0;
    long msIns = 0;
    long msMrg = 0;
    int i = 0;

    if (generateAllTestFiles(1) != 0) {
        return FM_ERR_FILE;
    }

    csv = fopen(csvFileName, "w");
    if (csv == NULL) {
        return FM_ERR_FILE;
    }

    fprintf(csv, "Size;InsertionSort_ms;MergeSort_ms\n");
    initStack(&st);

    for (i = 0; i < 5; i = i + 1) {
        if (loadStackFromFile(files[i], &st) != FM_SUCCESS) {
            fclose(csv);
            return FM_ERR_FILE;
        }
        t0 = clock();
        insertionSortStack(&st);
        msIns = ((long)(clock() - t0) * 1000L) / CLOCKS_PER_SEC;
        freeStack(&st);

        if (loadStackFromFile(files[i], &st) != FM_SUCCESS) {
            fclose(csv);
            return FM_ERR_FILE;
        }
        t0 = clock();
        mergeSortStack(&st);
        msMrg = ((long)(clock() - t0) * 1000L) / CLOCKS_PER_SEC;
        freeStack(&st);

        fprintf(csv, "%d;%ld;%ld\n", sizes[i], msIns, msMrg);
    }

    fclose(csv);
    return FM_SUCCESS;
}

int saveStackToFile(const char *fileName, const Stack *stack, const char *mode)
{
    FILE *file = NULL;
    const Node *curr = NULL;

    if (fileName == NULL || stack == NULL || mode == NULL) {
        return FM_ERR_FILE;
    }

    file = fopen(fileName, mode);
    if (file == NULL) {
        return FM_ERR_FILE;
    }

    curr = stack->top;
    while (curr != NULL) {
        fprintf(file, "%d ", curr->data);
        curr = curr->next;
    }
    fputs("\n", file);

    fclose(file);
    return FM_SUCCESS;
}