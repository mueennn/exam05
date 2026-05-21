#include "life.h"
#include <stdio.h>

int init_game(t_game *game,char *argv[])
{
    game->width = atoi(argv[1]);
    game->height = atoi(argv[2]);
    game->itorator = atoi(argv[3]);
    game->i = 0;
    game->j = 0;
    game->alive = 'O';
    game->dead = ' ';
    game->draw = 0;
    game->board = (char **)malloc((game->height) * sizeof(char *));
    if(!game->board)
        return(-1);
    for(int i = 0;i < game->height;i++)
    {
        game->board[i] = (char *)malloc((game->width) * sizeof(char ));
        if(!game->board[i])
        {
            free_board(game);
            return(-1);
        }
        for(int j = 0;j < game->width;j++)
        {
            game->board[i][j] = 'a';
        }
    }
    return(0);
}

void fill_board(t_game *game)
{
    char buffer;
    while(read(STDIN_FILENO,&buffer,1) == 1)
    {
        int flag = 0;
        switch(buffer)
        {
        case 'w':
            if(game->i > 0)
                game->i--;
            break;
        case 's':
            if(game->i < game->height - 1)
                game->i++;
            break;
        case 'a':
            if(game->j > 0)
                game->j--;
            break;
        case 'd':
            if(game->j < game->width - 1)
                game->j++;
            break;
        case 'x':
            game->draw = !(game->draw);
            break;
        default:
            flag = 1;
            break;
        }
        if(game->draw && (flag == 0))
        {
            if((game->i >= 0) && (game->i < game->height) && (game->j >= 0) && (game->j < game->width))
                game->board[game->i][game->j] = game->alive;
        }
    }
}


void print_game(t_game *game)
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

void free_board(t_game *game)
{
    if(game->board)
    {
        for(int i = 0;i < game->height;i++)
        {
            if(game->board[i])
                free(game->board[i]);
        }
        free(game->board);
    }
}

int find_neighbour(t_game *game,int i,int j)
{
    int count = 0;
    for(int di = -1;di < 2;di++)
    {
        for(int dj = -1;dj < 2;dj++)
        {
            if(di == 0 && dj == 0)
                continue;
            int ni = di + i;
            int nj = dj + j;
            if((ni >= 0) && (ni < game->height) && (nj >= 0) && (nj < game->height))
                if(game->board[ni][nj] == game->alive)
                    count++;
        }
    }
    return(count);
}

int play(t_game *game)
{
    char** temp = (char**)malloc((game->height) * sizeof(char *));
    if(!temp)
        return(-1);
    for(int i = 0;i < game->height;i++)
    {
        temp[i] = (char *)malloc((game->width) * sizeof(char));
        if(!temp[i])
        {
            for(int k = 0;k < i;k++)
            {
                free(temp[i]);
            }
            free(temp);
            return(-1);
        }
    }
    for(int i = 0;i < game->height;i++)
    {
        for(int j = 0;j < game->width;j++)
        {
            int neighbour = find_neighbour(game,i,j);
            if(game->board[i][j] == game->alive)
            {
                if(neighbour == 2 || neighbour == 3)
                    temp[i][j] = game->alive;
                else
                    temp[i][j] = game->dead;
            }
            else
            {
                if(neighbour == 3)
                    temp[i][j] = game->alive;
                else
                    temp[i][j] = game->dead;
            }
        }
    }
    free_board(game);
    game->board = temp;
    return(0);
}

int main(int argc,char *argv[])
{
    if(argc != 4)
        return(1);

    t_game game;

    if(init_game(&game,argv) == -1)
        return(1);

    fill_board(&game);

    print_game(&game);

    for(int i = 0;i < game.itorator;i++)
    {
        if(play(&game) == -1)
        {
            free_board(&game);
            return(1);
        }
    }
    print_board(&game);
    free_board(&game);
}