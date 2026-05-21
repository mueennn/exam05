#include "bsq.h"

#include <stdio.h>

int main(int argc,char **argv)
{
    if(argc < 2)
        return(1);

    t_map map;
    scan_grid(argv[1],map);
}