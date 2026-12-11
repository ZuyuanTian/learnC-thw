CC = cc
CFLAGS = -Wall -g
#CFLAGS = -Wall -g -O0 -fno-optimize-sibling-calls

all: ex22_main

ex22_main: ex22.o dbg.h

ex22.o: ex22.h

clean:
	rm -rf *.o ex22_main

.PHONY: all clean