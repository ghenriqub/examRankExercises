#ifndef BSQ_H
# define BSQ_H
# define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	int     lines, width;
	char    empt, obs, full;
	char**  map;
} BSQ;

#endif
