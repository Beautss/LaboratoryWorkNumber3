#include "generateNumbers.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateSingleNumber(int minVal, int maxVal)
{
    int range = 0;

    if (minVal > maxVal) {
        return minVal;
    }

    range = maxVal - minVal + 1;
    return minVal + (rand() % range);
}

int generateFileWithNumbers(
    const char *fileName,
    int count,
    int minVal,
    int maxVal
)
{
    FILE *file = NULL;
    int i = 0;
    int val = 0;

    if (fileName == NULL || count <= 0 || minVal > maxVal) {
        return GEN_ERR_ARGS;
    }

    file = fopen(fileName, "w");
    if (file == NULL) {
        return GEN_ERR_FILE;
    }

    for (i = 0; i < count; i = i + 1) {
        val = generateSingleNumber(minVal, maxVal);
        if ((i + 1) % NUMS_PER_LINE == 0 || i == count - 1) {
            fprintf(file, "%d\n", val);
        } else {
            fprintf(file, "%d ", val);
        }
    }

    fclose(file);
    return GEN_SUCCESS;
}

int generateAllTestFiles(int fullRegenerate)
{
    srand((unsigned int)time(NULL));

    if (generateFileWithNumbers("testGenerate.txt", 1000, -1000, 1000) != GEN_SUCCESS) {
        return 1;
    }

    if (fullRegenerate) {
        if (generateFileWithNumbers("test100.txt", 100, 0, 200) != GEN_SUCCESS ||
            generateFileWithNumbers("test1000.txt", 1000, 0, 3000) != GEN_SUCCESS ||
            generateFileWithNumbers("test5000.txt", 5000, -5000, 10000) != GEN_SUCCESS ||
            generateFileWithNumbers("test10000.txt", 10000, -2000, 10000) != GEN_SUCCESS ||
            generateFileWithNumbers("test50000.txt", 50000, -16000, 16000) != GEN_SUCCESS) {
            return 1;
        }
    }

    return 0;
}