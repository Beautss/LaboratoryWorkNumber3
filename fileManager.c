#include "fileManager.h"
#include "generateNumbers.h"
#include "insertionSort.h"
#include "mergeSort.h"
#include <stdio.h>
#include <windows.h>

#define RUNS 5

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

double getMedian(double arr[], int n)
{
    int i = 0;
    int j = 0;
    double temp = 0;

    for (i = 0; i < n - 1; i = i + 1) {
        for (j = 0; j < n - i - 1; j = j + 1) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    return (double)arr[n / 2];
}

int runBenchmarkToCsv(const char *csvFileName)
{
    LARGE_INTEGER freq;
    LARGE_INTEGER t0;
    LARGE_INTEGER t1;

    QueryPerformanceFrequency(&freq);

    const char *files[17] = {
        "test10.txt", "test50.txt", "test100.txt",
        "test200.txt", "test300.txt", "test400.txt",
        "test500.txt", "test750.txt", "test1000.txt",
        "test2500.txt", "test5000.txt", "test7500.txt",
        "test10000.txt", "test20000.txt", "test30000.txt",
        "test40000.txt", "test50000.txt"
    };
    const int sizes[17] = {
        10, 50, 100,
        200, 300, 400,
        500, 750, 1000,
        2500, 5000, 7500,
        10000, 20000, 30000,
        40000, 50000
    };
    FILE *csv = NULL;
    Stack st;
    double insRuns[RUNS];
    double mrgRuns[RUNS];
    double medIns = 0.0;
    double medMrg = 0.0;
    int i = 0;
    int r = 0;

    if (generateAllTestFiles(1) != 0) {
        return FM_ERR_FILE;
    }

    csv = fopen(csvFileName, "w");
    if (csv == NULL) {
        return FM_ERR_FILE;
    }

    fprintf(csv, "Size;InsertionSort_ns;MergeSort_ns\n");
    initStack(&st);

    for (i = 0; i < 17; i = i + 1) {
        for (r = 0; r < RUNS; r = r + 1) {
            if (loadStackFromFile(files[i], &st) != FM_SUCCESS) {
                fclose(csv);
                return FM_ERR_FILE;
            }
            QueryPerformanceCounter(&t0);
            insertionSortStack(&st);
            QueryPerformanceCounter(&t1);
            insRuns[r] = (double)(t1.QuadPart - t0.QuadPart) * 1000000000.0 / (double)freq.QuadPart;
            freeStack(&st);

            if (loadStackFromFile(files[i], &st) != FM_SUCCESS) {
                fclose(csv);
                return FM_ERR_FILE;
            }
            QueryPerformanceCounter(&t0);
            mergeSortStack(&st);
            QueryPerformanceCounter(&t1);
            mrgRuns[r] = (double)(t1.QuadPart - t0.QuadPart) * 1000000000.0 / (double)freq.QuadPart;
            freeStack(&st);
        }

        medIns = getMedian(insRuns, RUNS);
        medMrg = getMedian(mrgRuns, RUNS);

        fprintf(csv, "%d;%.0f;%.0f\n", sizes[i], medIns, medMrg);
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