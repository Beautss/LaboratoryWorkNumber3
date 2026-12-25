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
    const int sizes[17] = {
        10, 50, 100,
        200, 300, 400,
        500, 750, 1000,
        2500, 5000, 7500,
        10000, 20000, 30000,
        40000, 50000
    };
    const char *files[17] = {
        "test10.txt", "test50.txt", "test100.txt",
        "test200.txt", "test300.txt", "test400.txt",
        "test500.txt", "test750.txt", "test1000.txt",
        "test2500.txt", "test5000.txt", "test7500.txt",
        "test10000.txt", "test20000.txt", "test30000.txt",
        "test40000.txt", "test50000.txt"
    };
    const int minVals[17] = {
        0, 0, 0,
        0, 0, 0,
        -500, -1000, 0,
        -2500, -5000, -7500,
        -2000, -10000, -10000,
        -15000, -16000
    };
    const int maxVals[17] = {
        50, 100, 200,
        500, 1000, 1000,
        1000, 2000, 3000,
        5000, 10000, 10000,
        10000, 10000, 15000,
        15000, 16000
    };
    int i = 0;

    srand((unsigned int)time(NULL));

    if (generateFileWithNumbers("testGenerate.txt", 1000, -1000, 1000) != GEN_SUCCESS) {
        return 1;
    }

    if (fullRegenerate) {
        for (i = 0; i < 17; i = i + 1) {
            if (generateFileWithNumbers(files[i], sizes[i],
                                        minVals[i], maxVals[i]) != GEN_SUCCESS) {
                return 1;
            }
        }
    }

    return 0;
}