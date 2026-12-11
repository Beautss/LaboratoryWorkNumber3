CC = gcc
TARGET = lab3.exe

SRC = main3.c generateNumbers.c stack.c parser.c insertionSort.c mergeSort.c fileManager.c
OBJ = $(SRC:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) -c $< -o $@

clean:
	del /Q *.o $(TARGET) 2>nul || true