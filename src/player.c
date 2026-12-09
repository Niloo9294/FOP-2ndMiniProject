#include "../include/player.h"
#include "../include/util.h"
#include "../include/game.h"
#include <stdio.h>
#include <stdlib.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_RESET   "\x1b[0m"
#define ANSI_COLOR_CYAN    "\x1b[36m"

struct player * newplayer() //creat new player, scan their name, assigning ID...
{
    struct player * newplayer = malloc(sizeof(struct player));
    printf(ANSI_COLOR_CYAN"Enter your name please -> "ANSI_COLOR_RESET);
    scanf("%39s", newplayer->name);
    clearscreen();
    
    static int ID = 1;
    newplayer->ID = ID;
    ID++;
    
    static int score = 0;
    newplayer->score = score;

    return newplayer;                      
}

struct conditionofgame * condition() //asking player the condition of game, like board size and the condition of winning
{
    int n = 0; // n -> condition->board_size
    struct conditionofgame * condition = malloc(sizeof(struct conditionofgame));
    printf("determine the size of the game board (between 3 and 10) -> ");
    scanf("%d", &n);
    while(n != 3 && n != 4 && n != 5 && n != 6 && n != 7 && n != 8 && n != 9 && n != 10) 
    {
        printf(ANSI_COLOR_RED"Wrong input! try again -> "ANSI_COLOR_RESET);
        scanf("%d", &n);
    }
    condition->board_size = n;

    clearscreen();

    int m = 0; // m -> condition->condition_of_winning
    printf("determine the condition of winning (between 3 and 6) -> ");
    scanf("%d", &m);
    while((m != 3 && m != 4 && m != 5 && m != 6) || (m > n)) 
    {
        printf(ANSI_COLOR_RED"Wrong input! try again -> "ANSI_COLOR_RESET);
        scanf("%d", &m);
    }
    condition->condition_of_winning = m;

    clearscreen();

    return condition;
};


void deleteplayer(struct player * newplayer)
{
    free(newplayer);
}