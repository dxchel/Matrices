
# Makefile for gcc program Matrices
#Made by David Xchel

#VARIABLES
CC = gcc
CLIBS =  -lncurses
OBJECTS = obj/main.o

debug: CFLAGS = -g -Wall -Wextra
debug: obj ${OBJECTS} src/headers/*
	${CC} ${CFLAGS} ${CLIBS} ${OBJECTS} -o Matrices.exe

release: CFLAGS = -O3
release: clear obj ${OBJECTS}
	${CC} ${CFLAGS} ${CLIBS} ${OBJECTS} -o Matrices.exe
	make clean

obj:
	mkdir obj

${OBJECTS}: obj/%.o: src/%.c
	${CC} ${CFLAGS} ${CLIBS} -c $< -o $@

clear: clean
	rm -r Matrices.exe
clean:
	touch obj
	rm -r obj
