CC = cc
CFLAGS = -Wall -g

all: game_a game_b

game_a: main_a.o game_logic.o object.o
	$(CC) $(CFLAGS) $^ -o $@

game_b: main_b.o game_logic.o object.o
	$(CC) $(CFLAGS) $^ -o $@

#inlcude head files
game_a.o game_b.o game_logc.o: game_logic.h object.h
object.o: object.h  	

clean:
	rm -f *.o game_a game_b


.PHONY: all clean