CC = cc
CFLAGS = -Wall -g

all: main

main: myprtf.o
	$(CC) $(CFLAGS) myprtf.o -o main

myprtf.o: dbg.h
	$(CC) $(CFLAGS) -c myprtf.c -o myprtf.o

clean:
	rm -f main *.o

.PHONY: all clean