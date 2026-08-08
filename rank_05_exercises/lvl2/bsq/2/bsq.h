#ifndef BSQ_H
# define BSQ_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct {
    int     lines, cols;
    char    empt, obst, full;
    char    **map;
} BSQ;

#endif
