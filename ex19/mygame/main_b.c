#include<stdio.h>
#include "game_logic.h"

int Map_init(void *self)
{
    Map *map = self;
    Room *boss_office = NEW(Room, "you enter manager office, your boss: 你的贡献在哪里？");
    Room *large_office = NEW(Room, "a large office, there are many employees");
    Room *washroom = NEW(Room, "wash room, do you want to pee?");
    Room *kitchen = NEW(Room, "Kitchen, you found some tissue");
    Room *balcony = NEW(Room, "your mean learder: 你的工作不饱和?");

    boss_office->bad_guy = NEW(Monster, "Your boss");
    balcony->bad_guy = Object_new(sizeof(Monster), Super_evil_monsterProto, "Your mean leader");
    
    large_office->north = boss_office;
    boss_office->south = large_office;

    large_office->west = balcony;
    balcony->east = large_office;
    
    large_office->east = washroom;
    washroom->west = large_office;

    large_office->south = kitchen;
    kitchen->north = large_office;

    map->start = large_office;
    map->location = large_office;

    return 1;
}


int main(int argc, char *argv[]){

    Map *game = NEW(Map, "your lovely company");

    printf("You enter the ");
    game->location->_(describe)(game->location);

    while(process_input(game)) {
    }

    return 0;
}