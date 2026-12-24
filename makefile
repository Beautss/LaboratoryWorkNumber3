.PHONY: all clean run

all: lab3.exe

clean:
	del /f /q lab3.exe *.o

main3.o: main3.c
	gcc -c -o main3.o main3.c

stack.o: stack.c
	gcc -c -o stack.o stack.c

insertionSort.o: insertionSort.c
	gcc -c -o insertionSort.o insertionSort.c

mergeSort.o: mergeSort.c
	gcc -c -o mergeSort.o mergeSort.c

fileManager.o: fileManager.c
	gcc -c -o fileManager.o fileManager.c

generateNumbers.o: generateNumbers.c
	gcc -c -o generateNumbers.o generateNumbers.c

parser.o: parser.c
	gcc -c -o parser.o parser.c

lab3.exe: main3.o stack.o insertionSort.o mergeSort.o fileManager.o generateNumbers.o parser.o
	gcc -o lab3.exe main3.o stack.o insertionSort.o mergeSort.o fileManager.o generateNumbers.o parser.o

run: lab3.exe
	lab3.exe