#ifndef BSQ_H
# define BSQ_H
# define _POSIX_C_SOURCE 200809L
# include <stdio.h>
# include <stdlib.h>

typedef struct s_bsq {
	int		row, col;
	char	empty, obst, full;
	char	**map;
}	t_bsq;

#endif
