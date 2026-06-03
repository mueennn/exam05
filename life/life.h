#ifndef LIFE_H
#define LIFE_H

#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

typedef struct s_game
{
    int width;
    int height;
    int itorator;
    char **board;
}t_game;


#endif