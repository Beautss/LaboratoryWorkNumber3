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