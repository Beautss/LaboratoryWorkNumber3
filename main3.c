#include "generateNumbers.h"
#include "parser.h"
#include "stack.h"
#include "insertionSort.h"
#include "mergeSort.h"
#include "filemanager.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_BUF_SIZE 1024

#define INPUT_OK 0
#define INPUT_EOF 1
#define INPUT_TOO_LONG 2

int readLine(char *buf, int size);
int getMenuChoice(void);
void printStack(const Stack *stack);
void handleManualInput(Stack *stack);
int askRepeat(void);
int getSortChoice(void);
void showInsertionSort(Stack *stack);
void handleSortMenu(Stack *stack);
void showMergeSort(Stack *stack);

int readLine(char *buf, int size)
{
    char *nl = NULL;
    int ch = 0;

    if (fgets(buf, size, stdin) == NULL) {
        return INPUT_EOF;
    }

    nl = strchr(buf, '\n');
    if (nl != NULL) {
        *nl = '\0';
        return INPUT_OK;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {}
    return INPUT_TOO_LONG;
}

int getMenuChoice(void)
{
    char buf[64] = "";
    int idx = 0;
    int choice = 0;

    while (1) {
        fputs("\nЧто вы хотите сделать?\n", stdout);
        fputs("1 - Ввести числа вручную в стек\n", stdout);
        fputs("2 - Перегенерировать все тестовые файлы\n", stdout);
        fputs("3 - Провести бенчмарк и сохранить как csv\n", stdout);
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
            if (buf[idx] == '\0' && (choice >= 1 && choice <= 3)) {
                return choice;
            }
        }

        fputs("Ошибка\n", stderr);
        choice = 0;
    }
}

int getSortChoice(void)
{
    char buf[64] = "";
    int idx = 0;
    int choice = 0;

    while(1) 
    {
        fputs("\nСпособ сортировки:\n", stdout);
        fputs("1 - Сортировка вставками\n", stdout);
        fputs("2 - Сортировка слиянием\n", stdout);
        fputs("Ваш выбор: ", stdout);

        if (readLine(buf, sizeof(buf)) == INPUT_EOF) 
        {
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

        fputs("Ошибка: введите 1 или 2\n", stderr);
        choice = 0;
    }
}

void printStack(const Stack *stack)
{
    const Node *curr = stack->top;

    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }
    fputs("NULL\n", stdout);
}

void showInsertionSort(Stack *stack)
{
    int status = SORT_SUCCESS;

    if (stack == NULL) {
        return;
    }

    fputs("До сортировки: ", stdout);
    printStack(stack);

    status = insertionSortStack(stack);

    if (status == SORT_ERR_ARGS) {
        fputs("Ошибка сортировки: некорректный указатель на стек\n", stderr);
        return;
    }
    if (status == SORT_ERR_MEM) {
        fputs("Ошибка сортировки: не хватило оперативной памяти\n", stderr);
        return;
    }

    fputs("После сортировки: ", stdout);
    printStack(stack);
}

void showMergeSort(Stack *stack)
{
    int status = MERGE_SUCCESS;

    if (stack == NULL) {
        return;
    }

    fputs("До сортировки: ", stdout);
    printStack(stack);

    status = mergeSortStack(stack);

    if (status == MERGE_ERR_ARGS) {
        fputs("Ошибка сортировки: некорректный указатель на стек\n", stderr);
        return;
    }
    if (status == MERGE_ERR_MEM) {
        fputs("Ошибка сортировки: не хватило оперативной памяти\n", stderr);
        return;
    }

    fputs("После сортировки: ", stdout);
    printStack(stack);
}

void handleManualInput(Stack *stack)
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
        handleSortMenu(stack);
        freeStack(stack);
    }
}

void handleSortMenu(Stack *stack) 
{
    int sortChoice = 0;
    
    saveStackToFile("data.txt", stack, "w");
    sortChoice = getSortChoice();

    if(sortChoice == -1) {
        fputs("\nКонец ввода. EOF", stderr);
        return;
    }

    if (sortChoice == 1) {
        showInsertionSort(stack);
    }
    else if (sortChoice == 2) {
        showMergeSort(stack);
    }

    saveStackToFile("data.txt", stack, "a");
}

int askRepeat(void)
{
    char buf[64] = "";
    int idx = 0;
    int status = INPUT_OK;
    char ch = '\0';

    while (1) {
        fputs("\nПродолжить работу? (t/f): ", stdout);
        status = readLine(buf, sizeof(buf));
        if (status == INPUT_EOF) {
            return 0;
        }
        if (status == INPUT_TOO_LONG) {
            fputs("Ошибка: введите только 't' или 'f'\n", stderr);
            continue;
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

int main(int argc, char *argv[])
{
    Stack myStack;
    int choice = 0;
    int run = 1;

    initStack(&myStack);

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        FILE *fp = fopen(argv[2], "r");
        int num = 0;

        if (fp == NULL) {
            fputs("Ошибка: не удалось открыть указанный файл\n", stderr);
            return EXIT_FAILURE;
        }

        while (fscanf(fp, "%d", &num) == 1) {
            pushValue(&myStack, num);
        }
        fclose(fp);

        fputs("Введенный ряд (до сортировки): ", stdout);
        printStack(&myStack);

        if (mergeSortStack(&myStack) != MERGE_SUCCESS) {
            fputs("Ошибка сортировки\n", stderr);
            freeStack(&myStack);
            return EXIT_FAILURE;
        }

        fputs("Отсортированный ряд: ", stdout);
        printStack(&myStack);

        freeStack(&myStack);
        return EXIT_SUCCESS;
    }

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
        } 
        else if (choice == 2) {
            if (generateAllTestFiles(1) != 0) {
                fputs("Ошибка при генерации тестовых файлов\n", stderr);
                freeStack(&myStack);
                return EXIT_FAILURE;
            }
        }
        else if (choice == 3) {      
            fputs("Загрузка...\n", stderr);
            fputs("Это может занять некоторое время\n", stderr);
            if (runBenchmarkToCsv("results.csv") != FM_SUCCESS) {
                fputs("Ошибка при проведении замеров или записи в csv\n", stderr);
                freeStack(&myStack);
                return EXIT_FAILURE;
            }
            fputs("Готово!\n", stdout);
        }
        run = askRepeat();
    }
    freeStack(&myStack);
    return EXIT_SUCCESS;
}