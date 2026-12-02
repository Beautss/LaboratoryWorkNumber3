#include "generateNumbers.h"
#include "parser.h"
#include "stack.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define INPUT_BUF_SIZE 1024

#define INPUT_OK 0
#define INPUT_EOF 1

static int generateAllTestFiles(int fullRegenerate)
{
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

static int readLine(char *buf, int size)
{
    char *nl = NULL;
    int ch = 0;

    if (fgets(buf, size, stdin) == NULL) {
        return INPUT_EOF;
    }

    nl = strchr(buf, '\n');
    if (nl != NULL) {
        *nl = '\0';
    } else {
        while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {}
    }

    return INPUT_OK;
}

static int getMenuChoice(void)
{
    char buf[64] = "";
    int idx = 0;
    int choice = 0;

    while (1) {
        fputs("\nЧто вы хотите сделать?\n", stdout);
        fputs("1 - Ввести числа вручную в стек\n", stdout);
        fputs("2 - Перегенерировать все тестовые файлы\n", stdout);
        fputs("Ваш выбор: ", stdout);

        if (readLine(buf, sizeof(buf)) == INPUT_EOF) {
            return -1;
        }

        idx = 0;
        while (isspace((unsigned char)buf[idx])) {
            idx = idx + 1;
        }

        if (isdigit((unsigned char)buf[idx])) {
            choice = buf[idx] - '0';
            idx = idx + 1;
            while (isspace((unsigned char)buf[idx])) {
                idx = idx + 1;
            }
            if (buf[idx] == '\0' && (choice == 1 || choice == 2)) {
                return choice;
            }
        }

        fputs("Ошибка\n", stderr);
        choice = 0;
    }
}

static void printStack(const Stack *stack)
{
    const Node *curr = stack->top;

    printf("Загружено в стек (%d шт.): ", stack->size);
    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }
    fputs("NULL\n", stdout);
}

static void handleManualInput(Stack *stack)
{
    char inputBuf[INPUT_BUF_SIZE] = "";
    int status = INPUT_OK;

    fputs("\nВведите целые числа через пробел: ", stdout);
    status = readLine(inputBuf, sizeof(inputBuf));

    if (status == INPUT_EOF) {
        fputs("\nКонец ввода (EOF).\n", stderr);
        return;
    }

    status = parseNumbersToStack(inputBuf, stack);

    if (status == PARSE_EMPTY) {
        fputs("Ошибка: пустой ввод\n", stderr);
    } else if (status == PARSE_BAD_FORMAT) {
        fputs("Ошибка: допустимы только целые числа и пробелы\n", stderr);
    } else if (status == PARSE_OVERFLOW) {
        fputs("Ошибка: число выходит за пределы типа int\n", stderr);
    } else if (status == PARSE_MEM_ERR) {
        fputs("Ошибка: не хватило оперативной памяти\n", stderr);
    } else {
        printStack(stack);
        freeStack(stack);
    }
}

static int askRepeat(void)
{
    char buf[64] = "";
    int idx = 0;
    char ch = '\0';

    while (1) {
        fputs("\nПродолжить работу? (t/f): ", stdout);
        if (readLine(buf, sizeof(buf)) == INPUT_EOF) {
            return 0;
        }

        idx = 0;
        while (isspace((unsigned char)buf[idx])) {
            idx = idx + 1;
        }

        ch = (char)tolower((unsigned char)buf[idx]);
        if (ch == 't' || ch == 'f') {
            idx = idx + 1;
            while (isspace((unsigned char)buf[idx])) {
                idx = idx + 1;
            }
            if (buf[idx] == '\0') {
                return (ch == 't');
            }
        }

        fputs("Ошибка: введите только 't' или 'f'\n", stderr);
    }
}

int main(void)
{
    Stack myStack;
    int choice = 0;
    int run = 1;

    srand((unsigned int)time(NULL));
    initStack(&myStack);

    if (generateAllTestFiles(0) != 0) {
        fputs("Ошибка: не удалось создать testGenerate.txt\n", stderr);
        return EXIT_FAILURE;
    }

    while (run) {
        choice = getMenuChoice();
        if (choice == -1) {
            fputs("\nКонец ввода\n", stderr);
            break;
        }

        if (choice == 1) {
            handleManualInput(&myStack);
        } else if (choice == 2) {
            if (generateAllTestFiles(1) != 0) {
                fputs("Ошибка при генерации тестовых файлов\n", stderr);
                freeStack(&myStack);
                return EXIT_FAILURE;
            }
}

        run = askRepeat();
    }

    freeStack(&myStack);
    return EXIT_SUCCESS;
}