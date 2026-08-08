#include <stdio.h>
#include <stdlib.h>#include <sys/types.h>
typedef struct s_bsq {
	int		lines;
	int		width;
	char	empt;
	char	obs;
	char	full;
	char	**map;
} t_bsq;

int	min3(int a, int b, int c)
{
	int	m = a;
	if (b < m)
		m = b;
	if (c < m)
		m = c;
	return (m);
}

int	parse(t_bsq *b, FILE *f)
{

}

void	solve(t_bsq *b)
{
	int	**d = calloc(b->row, sizeof(int *));
	int	best = 0, bi = 0, bj = 0;

	for (int i = 0; i < b->row; i++)
	{
		d[i] = calloc(b->col, sizeof(int));
		for (int j = 0; j < b->col; j++)
		{
			if (b->map[i][j] == b->obst)
				d[i][j] = 0;
			else if (i == 0 || j == 0)
				d[i][j] = 1;
			else
				d[i][j] = 1 + min3(d[i-1][j], d[i][j-1], d[i-1][j-1]);
			if (d[i][j] > best)
			{
				best = d[i][j];
				bi = i;
				bj = j;
			}
		}
	}
	for (int i = bi - best + 1; i <= bi; i++)
		for (int j = bj - best + 1; j <= bj; j++)
			b->map[i][j] = b->full;
	for (int i = 0; i < b->row; i++)
		free(d[i]);
	free(d);
}

void	run(FILE *f)
{
	t_bsq	b = {0};

	if (parse(&b, f))
	{
		solve(&b);
		for (int i = 0; i < b.row; i++)
			printf("%s\n", b.map[i]);
	}
	else
		printf("Error: invalid map\n");
	if (b.map)
		for (int i = 0; i < b.row; i++)
			free(b.map[i]);
	free(b.map);
}

int	main(int ac, char **av)
{
	if (ac < 2)
		return (run(stdin), 0);
	for (int i = 1; i < ac; i++)
	{
		FILE	*f = fopen(av[i], "r");
		if (!f)
			printf("Error: cannot open file\n");
		else
		{
			run(f);
			fclose(f);
		}
		if (i != ac - 1)
			printf("\n");
	}
	return (0);
}
