#define GEN_SUCCESS 0
#define GEN_ERR_ARGS 1
#define GEN_ERR_FILE 2

#define NUMS_PER_LINE 5

int generateSingleNumber(int minVal, int maxVal);
int generateFileWithNumbers(
    const char *fileName,
    int count,
    int minVal,
    int maxVal
);
int generateAllTestFiles(int fullRegenerate);