#ifndef BSQ_H
# define BSQ_H
# define _GNU_SOURCE

# include <stdio.h>
# include <stdlib.h>

typedef struct {
    int     lines, width;
    char    empt, obst, full;
    char    **map;
} BSQ;

#endif
