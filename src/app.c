#include "../include/app.h"
#include "../include/util.h"
#include "../include/game.h"
#include "../include/player.h"
#include <stdio.h>
#include <stdlib.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

void menu()
{
    struct game new_game;
    clearscreen();
    puts(" ");
    puts("      .-'-.                          .-'-.    ");
    puts("     :     '--.       "ANSI_COLOR_RED"WELCOME"ANSI_COLOR_RESET"   (((('     ;   ");
    puts("      '.. ( ()()_O      "ANSI_COLOR_RED"TO"ANSI_COLOR_RESET"    O_()() ) ..'    ");
    puts("    .-'-./( (_____)     "ANSI_COLOR_RED"MY"ANSI_COLOR_RESET"     (_____/ )|.-'-.   ");
    puts("   ;     (_______/     "ANSI_COLOR_RED"GAME"ANSI_COLOR_RESET"     |_______/     ;   ");
    puts("    '...'___|__|____              __/  | '...'   ");
    puts("       /|__||__||__/|          /|_ |__/ _/|    ");
    puts("       || /_    _| //         || /   |   //  ");
    puts("      _/_)(_)  (_)(_|_       _/_)/ / / /(_|_  ");
    puts("          |__/|__/            (_(_(_()_)_)_)   ");
    puts("           //  //                (__)(__)     ");
    puts("       .-.//  / .-.            .-.||  ||.-.   ");
    puts("      (_____)(_____)          (____)  (____)   ");
    puts(" ");
    puts(" ");
    printf(ANSI_COLOR_YELLOW"      ----click ENTER to go to the menu----\n" ANSI_COLOR_RESET);
    getchar();
    clearscreen();
    while(1)
    {
        puts(" ");
        puts(ANSI_COLOR_CYAN "1.HELP" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_BLUE "2.START A NEW GAME" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_CYAN"3.RESET"ANSI_COLOR_RESET);
        puts(ANSI_COLOR_BLUE "4.SCORE BOARD"ANSI_COLOR_RESET);
        puts(ANSI_COLOR_CYAN "5.EXIT" ANSI_COLOR_RESET);
        puts(" ");
        printf(ANSI_COLOR_MAGENTA"Enter your command please -> "ANSI_COLOR_RESET);
        int command;
        scanf("%d", &command);
        getchar();
        clearscreen();

        if(command == 1)
        {
            puts(ANSI_COLOR_MAGENTA"Tic tac toe or Xs and Os is a game for two players who take turns marking the spaces in a 3 by 3 grid with X or O. the first player plays as 'X' and the second player plays as 'O' "ANSI_COLOR_RESET);
            puts(ANSI_COLOR_BLUE"The player who succeeds in placing three of their marks in a horizontal, vertical, or diagonal row is the winner; "ANSI_COLOR_RESET);
            puts(ANSI_COLOR_BLUE"Otherwise they will draw. but in this game we want to play another version of tic tac toe which is called ''variable sized tic tac toe'' !"ANSI_COLOR_RESET);
            puts(ANSI_COLOR_CYAN"in this version the user is asked for the size of the gameboard which represents the rows and the columns of the game (which can be between 3 and 10), in the next step, the user determines the condition of winning and must Choose one of the options 3,4,5,6 as desired." ANSI_COLOR_RESET);
            puts(ANSI_COLOR_CYAN"then the players should enter the coordinate of the cell they want to put their symbols one by one."ANSI_COLOR_RESET);
            printf(ANSI_COLOR_RED"\n\nWARNING : also you should know that if you enter a coordinate which is out of the gameboard, YOU WILL LOSE YOUR TURN!"ANSI_COLOR_RESET);
            printf(ANSI_COLOR_YELLOW"\n\n\n----click ENTER to back to the menu----\n"ANSI_COLOR_RESET);
            getchar();
            clearscreen();
        }
        else if(command == 2)
        {
            new_game = * newgame();
            printf(ANSI_COLOR_BLUE"PLAYER #1 "ANSI_COLOR_RESET);
            new_game.playerX = * newplayer();
            printf(ANSI_COLOR_BLUE"PLAYER #2 "ANSI_COLOR_RESET);
            new_game.playerO = * newplayer();
            new_game.cog = * condition();
            new_game.ttt = * newtictactoe();
            playgame(&new_game);
        }
        else if(command == 3)
        {
            reset(&new_game);
        }
        else if(command == 4)
        {
            show_score(&new_game);
        }
        else if(command == 5)
        {
            return;
        }
    }
}

void run()
{
    menu();
}