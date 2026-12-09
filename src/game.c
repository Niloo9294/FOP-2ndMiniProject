#include "../include/game.h"
#include "../include/util.h"
#include "../include/player.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_RESET   "\x1b[0m"

struct tictactoe * newtictactoe() //create a clean(filling all of the cells with space) gameboard for game
{
    struct tictactoe * newtictactoe = malloc(sizeof(struct tictactoe)); 
    int i;
    int j;
    for(i = 0; i < 10; i++)
    {
        for(j = 0; j < 10; j++)
        {
            newtictactoe->paper[i][j].symbol = ' ';
        }
    }
    return newtictactoe;
}


struct game * newgame() 
{
    struct game * newgame = malloc(sizeof(struct game));
    newgame->turn = 'X';
    
    return newgame;
}


void drawtictactoe(struct tictactoe * const ttt, int board_size) //drawing the gameboard as requested
{
    int i;
    int j;
    int x;
    int y;

    for(i = 0; i < board_size; i++)
    {
        for(j = 0; j < board_size / 2;    )
        {
            for(y = 0; y < board_size - 1; y++)
            {
                printf(ANSI_COLOR_MAGENTA" %c |"ANSI_COLOR_RESET, ttt->paper[i][j].symbol);
                j++;
            }
            printf(ANSI_COLOR_MAGENTA" %c "ANSI_COLOR_RESET, ttt->paper[i][j].symbol);
            
            if(i != (board_size - 1))
            {   
                printf("\n");
                for(x = 0; x < board_size - 1; x++)
                printf(ANSI_COLOR_MAGENTA"---|"ANSI_COLOR_RESET);
                printf(ANSI_COLOR_MAGENTA"---"ANSI_COLOR_RESET);
            } 
        }
        printf("\n");
    }
    printf("\n");
}


bool checkforresult(const struct tictactoe * const ttt, int board_size, int condition_of_winning) 
//checking if we have a winner ,if we have a winner it will return true, if not it will return false
{
    int i;
    int j;  
    int count;
    char first;

    //row checking 
    for(i = 0; i < board_size ; i++)
    {
        count = 1;
        for(j = 0; j < board_size - 1; j++)
        {
            if(ttt->paper[i][j].symbol == ' ') //if the cell was empty we dont check the sequence and we jump into the next cell and reset the count
            {
                count = 1;
                continue;
            }
            if(ttt->paper[i][j].symbol == ttt->paper[i][j + 1].symbol) //check the Sequence condition to win
            {
                count++;
            }
            else //If the sequence condition of winning was not met, we reset the count
            {
                count = 1;
            }
            if(count == condition_of_winning)
            {
                return true;
            }
        }  
    }

    //column checking
    for(j = 0; j < board_size ; j++)
    {
        count = 1;
        for(i = 0; i < board_size - 1; i++)
        {
            if(ttt->paper[i][j].symbol == ' ') //if the cell was empty we dont check the sequence and we jump into the next cell and reset the count
            {
                count = 1;
                continue;
            }
            if(ttt->paper[i][j].symbol == ttt->paper[i + 1][j].symbol) //check the Sequence condition to win
            {
                count++;
            }
            else //If the sequence condition of winning was not met, we reset the count
            {
                count = 1;
            }
            if(count == condition_of_winning)
            {
                return true;
            }
        }
    }

    //main diagonal and above the main diagonal checking
    for(j = 0; j <= board_size - condition_of_winning ; j++)
    {
        count = 1;
        for(i = 0; j + i < board_size - 1; i++)
        {
            if(ttt->paper[i][j + i].symbol == ' ') //if the cell was empty we dont check the sequence and we jump into the next cell and reset the count
            {
                count = 1;
                continue;
            }
            if(ttt->paper[i][j + i].symbol == ttt->paper[i + 1][j + i + 1].symbol) //check the Sequence condition to win
            {
                count++;
            }
            else //If the sequence condition of winning was not met, we reset the count
            {
                count = 1;
            }
            if(count == condition_of_winning)
            {
                return true;
            }
        }
    }

    //bottom of the main diagonal checking
    for(i = 1; i <= board_size - condition_of_winning + 1; i++)
    {
        count = 1;
        for(j = 0; i + j < board_size - 1; j++)
        {        
            if(ttt->paper[j + i][j].symbol == ' ') //if the cell was empty we dont check the sequence and we jump into the next cell and reset the count
            {
                count = 1;
                continue;
            }
            if(ttt->paper[j + i][j].symbol == ttt->paper[i + j + 1][j + 1].symbol) //check the Sequence condition to win
            {
                count++;
            }
            else //If the sequence condition of winning was not met, we reset the count
            {
                count = 1;
            }
            if(count == condition_of_winning)
            {
                return true;
            }
        }
    }

    //Subsidiary diagonal and above the Subsidiary diagonal checking
    for(j = board_size - 1; j >= condition_of_winning - 1; j--)
    {
        count = 1;
        for(i = 0; i <= j; i++)
        {    
            if(ttt->paper[i][j - i].symbol == ' ') //if the cell was empty we dont check the sequence and we jump into the next cell and reset the count
            {
                count = 1;
                continue;
            }
            if(ttt->paper[i][j - i].symbol == ttt->paper[i + 1][j - i - 1].symbol) //check the Sequence condition to win
            {
                count++;
            }
            else //If the sequence condition of winning was not met, we reset the count
            {
                count = 1;
            }
            if(count == condition_of_winning)
            {
                return true;
            }
        }
    }

    //bottom of the Subsidiary diagonal checking
    for(i = 0; i < board_size - condition_of_winning; i++)
    {
        puts(" ");
        count = 1;
        for(j = board_size - 1; i + board_size - j < board_size; j--)
        {
            if(ttt->paper[board_size - j + i][j].symbol == ' ') //if the cell was empty we dont check the sequence and we jump into the next cell and reset the count
            {
                count = 1;
                continue;
            }
            if(ttt->paper[board_size - j + i][j].symbol == ttt->paper[board_size - j + i + 1][j - 1].symbol) //check the Sequence condition to win
            {
                count++;
            }
            else //If the sequence condition of winning was not met, we reset the count
            {
                count = 1;
            }
            if(count == condition_of_winning)
            {
                return true;
            }
        }
    }
    return false;
}


void playgame(struct game * play) //running the game... asking players the row and the column of the cell to fill it with their symbols 
{
    int n = play->cog.board_size;
    bool win_X = false;
    bool win_O = false;
    play->ttt.X = 0;
    play->ttt.O = 0;
    unsigned int count_X = 0;
    unsigned int count_O = 0;
    
    while(win_X == false && win_O == false && count_X + count_O < n * n)
    {
        if(play->turn == 'X') //X's turn to play ,
        {
            printf("\n");
            printf("%s choose the row(between 0 and %d) -> ", play->playerX.name, play->cog.board_size - 1);
            scanf("%d", &play->rowcol.row);
            printf("%s choose the col(between 0 and %d) -> ", play->playerX.name, play->cog.board_size - 1);
            scanf("%d", &play->rowcol.col);
            printf("\n");
            
            if(play->ttt.paper[play->rowcol.row][play->rowcol.col].symbol == ' ')
            {
                play->ttt.paper[play->rowcol.row][play->rowcol.col].symbol = 'X';  
                drawtictactoe(&play->ttt, play->cog.board_size);
                win_X = checkforresult(&play->ttt,play->cog.board_size,play->cog.condition_of_winning);
                play->ttt.X++;
                count_X = play->ttt.X;
                play->turn = 'O'; //Switching turns
            }
            else
            {
                puts(ANSI_COLOR_RED "the cell has already been taken! try again :)"ANSI_COLOR_RESET);
            }
        }

        else if(play->turn == 'O') //O's turn to play
        {
            printf("\n");
            printf("%s choose the row(between 0 and %d) -> ", play->playerO.name, play->cog.board_size - 1);
            scanf("%d", &play->rowcol.row);
            printf("%s choose the col(between 0 and %d) -> ", play->playerO.name, play->cog.board_size - 1);
            scanf("%d", &play->rowcol.col);
            printf("\n");

            if(play->ttt.paper[play->rowcol.row][play->rowcol.col].symbol == ' ')
            {
                play->ttt.paper[play->rowcol.row][play->rowcol.col].symbol = 'O';  
                drawtictactoe(&play->ttt, play->cog.board_size);
                win_O = checkforresult(&play->ttt,play->cog.board_size,play->cog.condition_of_winning);
                play->ttt.O++;
                count_O = play->ttt.O;
                play->turn = 'X'; //Switching turns
            }
            else
            {
                puts(ANSI_COLOR_RED "the cell has already been taken! try again :)"ANSI_COLOR_RESET);
            }
        }
    }
    
    //printing and checking who is the winner or the loser or if if the game ended in a draw
    if(win_O == true)
    {
        play->playerO.score++;
        printf(ANSI_COLOR_GREEN"\n*.*.* %s WON!!! *.*.*\n\n"ANSI_COLOR_RESET, play->playerO.name);
        puts(ANSI_COLOR_GREEN"_.--.__.--.__.--.__.--.__.--.__.--.__.--._\n"ANSI_COLOR_RESET);
    }
    else if(win_X == true)
    {
        play->playerX.score++;
        printf(ANSI_COLOR_GREEN"\n*.*.* %s WON!!! *.*.*\n\n" ANSI_COLOR_RESET, play->playerX.name);
        puts(ANSI_COLOR_GREEN"_.--.__.--.__.--.__.--.__.--.__.--.__.--._\n"ANSI_COLOR_RESET);
    }
    else
    {
        puts(ANSI_COLOR_YELLOW "\n----DRAW!----\n\n"ANSI_COLOR_RESET);
        puts(ANSI_COLOR_YELLOW"_.--.__.--.__.--.__.--.__.--.__.--.__.--._\n"ANSI_COLOR_RESET);
    }
    
    xo(play);
    printf("\n\n\n");
}

void show_score(struct game * score) //printing their scores
{
    printf(ANSI_COLOR_GREEN"*** %s score : %d ***\n"ANSI_COLOR_RESET, score->playerX.name, score->playerX.score);
    printf(ANSI_COLOR_GREEN"*** %s score : %d ***\n"ANSI_COLOR_RESET, score->playerO.name, score->playerO.score);
    puts(" ");
}

void xo(struct game * xo_number) //printing the number of 'X' and 'O'
{
    puts(" ");
    printf("the number of Xs used: %u\n", xo_number->ttt.X);
    printf("the number of Os used: %u\n", xo_number->ttt.O);
}

void clearpaper(struct tictactoe * ttt)
{
    free(ttt);
}

void deletetictactoe(struct tictactoe * newtictactoe)
{
    free(newtictactoe);
}

void deletegame(struct game * newgame)
{
    free(newgame);
}

void reset(struct game * const reset_game) //free the allocated memories and reseting the game
{
    clearpaper(&reset_game->ttt);
    deletetictactoe(&reset_game->ttt);
    deletegame(reset_game);
}
