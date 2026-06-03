#include "life.h"
#include <stdio.h>


static void init_game(t_game *game,char *argv[])
{
    game->width = atoi(argv[1]);
    game->height = atoi(argv[2]);
    game->itorator = atoi(argv[3]);
    game->board = malloc(game->height * sizeof(char *));
    for(int i = 0;i < game->height;i++)
    {
        game->board[i] = malloc(game->height * sizeof(char));
        for(int j = 0;j < game->width;j++)
        {
            game->board[i][j] = ' ';
        }
    }
}

static void fill_board(t_game *game)
{
    char buffer;
    int i = 0;
    int j = 0;
    bool draw = false;
    while(read(0,&buffer,1) == 1)
    {
        switch(buffer)
        {
        case 'w':
        {
            if(i > 0)
                i--;
            break;
        }
        case 's':
            if(i < game->height - 1)
                i++;
            break;
        case 'a':
            if(j > 0)
                j--;
            break;
        case 'd':
            if(j < game->width - 1)
                j++; 
            break;
        case 'x':
            draw = !draw;
            break;
        default:
            continue;
        }
        if(draw && i >= 0 && j >= 0 && i < game->height && j < game->width)
            game->board[i][j] = 'O';
    }
}

static void draw_board(t_game *game)
{
    for(int i = 0;i < game->height;i++)
    {
        for(int j = 0;j < game->width;j++)
        {
            putchar(game->board[i][j]);
        }
        putchar('\n');
    }
}

static int numneigh(t_game *game,int i,int j)
{
    int result = 0;
    for(int di = -1;di < 2;di++)
    {
        for(int dj = -1;dj < 2;dj++)
        {
            if(di == 0 && dj == 0)
                continue;
            int ni = i + di;
            int nj = j + dj;
            if(ni >= 0 && nj >= 0 && nj < game->height && nj < game->width)
                if(game->board[i][j] == 'O')
                    result++;
        }
    }
    return(result);
}

static void play_game(t_game *game)
{
    char** temp = malloc(game->height * sizeof(char *));
    for(int i = 0;i < game->height;i++)
    {
        temp[i] = malloc(game->width * sizeof(char));
    }
    for(int i = 0;i < game->height;i++)
    {
        for(int j = 0;j < game->width;j++)
        {
            int neigh = numneigh(game,i,j);
            if(game->board[i][j] == 'O')
            {
                if(neigh == 2 || neigh == 3)
                {
                    temp[i][j] = 'O';
                }
                else
                {
                    temp[i][j] = ' ';
                }
            }
            else
            {
                if(neigh == 3)
                {
                    temp[i][j] = 'O';
                }
                else
                {
                    temp[i][j] = ' ';
                }
            }
        }
    }
}

int main(int argc,char *argv[])
{
    if(argc != 4)
        return(1);

    t_game game;

    init_game(&game,argv);
    fill_board(&game);
    for(int i = 0;i < game.itorator;i++)
    {
        play_game(&game);
    }
    draw_board(&game);

}