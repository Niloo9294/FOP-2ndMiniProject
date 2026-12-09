#ifndef guard3
#define guard3

struct player
{
    char name[40]; 
    int ID;
    int score;
};

struct conditionofgame
{
    int board_size;
    int condition_of_winning;
};

void deleteplayer(struct player *);
struct player * newplayer();
struct conditionofgame * condition();


#endif