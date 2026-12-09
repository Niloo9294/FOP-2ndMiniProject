#ifndef guard2
#define guard2
#include "player.h"
#include <stdbool.h>

struct mark
{
    int row;
    int col;
    char symbol;
};

struct tictactoe
{
    struct mark paper[10][10];
    unsigned int X;
    unsigned int O;
};

struct game
{   
    struct player playerX; 
    struct player playerO;
    struct conditionofgame cog;
    struct tictactoe ttt; 
    struct mark rowcol;
    char turn;
};

void deletetictactoe(struct tictactoe *);
void deletegame(struct game *);
void drawtictactoe(struct tictactoe * const , int);
bool checkforresult(const struct tictactoe * const, int, int);
void reset(struct game * const); 
void clearpaper(struct tictactoe *);
void playgame(struct game *);
void show_score(struct game *);
void xo(struct game *);
struct tictactoe * newtictactoe();
struct game * newgame();

#endif