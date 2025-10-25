CC=gcc
CPP=g++
CFLAGS=-Wall -g -std=c++20
EXE=ThIO

all: main.o
	$(CPP) $(CFLAGS) main.o -o $(EXE)

main.o: main.cpp
	$(CPP) $(CFLAGS) -c main.cpp
clean:
	rm -f main.o $(ThIO)
