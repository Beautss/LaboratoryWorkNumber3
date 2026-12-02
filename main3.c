#include "generateNumbers.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    srand((unsigned int)time(NULL));

    if (generateFileWithNumbers("testGenerate.txt", 1000, -1000, 1000) != GEN_SUCCESS ||
        generateFileWithNumbers("test100.txt", 100, 0, 200) != GEN_SUCCESS ||
        generateFileWithNumbers("test1000.txt", 1000, 0, 3000) != GEN_SUCCESS ||
        generateFileWithNumbers("test5000.txt", 5000, -5000, 10000) != GEN_SUCCESS ||
        generateFileWithNumbers("test10000.txt", 10000, -2000, 10000) != GEN_SUCCESS ||
        generateFileWithNumbers("test50000.txt", 50000, -16000, 16000) != GEN_SUCCESS) {
        fputs("bad\n", stderr);
        return EXIT_FAILURE;
    }

    fputs("ок\n", stdout);
    return EXIT_SUCCESS;
}