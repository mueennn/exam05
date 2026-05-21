#ifndef LIFE_H
#define LIFE_H

#include <stdlib.h>
#include <unistd.h>

typedef struct s_game
{
    int width;
    int height;
    int itorator;
    int i;
    int j;
    char alive;
    char dead;
    int draw;
    char **board;
}t_game;

void free_board(t_game *game);
void print_game(t_game *game);
void fill_board(t_game *game);
int init_game(t_game *game,char *argv[]);
#endif