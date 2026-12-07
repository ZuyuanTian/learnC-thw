#include<stdio.h>
#include "game_logic.h"

int Map_init(void *self)
{
    Map *map = self;
    Room *hall = NEW(Room, "great Hall");
    Room *throne = NEW(Room, "The throne room");
    Room *arena = NEW(Room, "The arena, with the minotaur");
    Room *kitchen = NEW(Room, "Kitchen, you have the knife now");
    Room *yard = NEW(Room, "you enter the Yard, Oops, there is a super evil minotaur with 50 hit points");

    arena->bad_guy = NEW(Monster, "The evil minotaur");
    yard->bad_guy = Object_new(sizeof(Monster), Super_evil_monsterProto, "The super evil minotaur");
    throne->bad_guy = NEW(Monster, "The evil minotaur");

    hall->north = throne;
    throne->west = arena;
    throne->east = kitchen;
    throne->south = hall;
    throne->north = yard;
    arena->east = throne;
    kitchen->west = throne;
    yard->south = throne;

    map->start = hall;
    map->location = hall;

    return 1;
}


int main(int argc, char *argv[]){

    Map *game = NEW(Map, "The Hall of the Minotaur.");

    printf("You enter the ");
    game->location->_(describe)(game->location);

    while(process_input(game)) {
    }

    return 0;
}