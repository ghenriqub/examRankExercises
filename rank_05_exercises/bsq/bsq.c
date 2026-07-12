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

int	min(int a, int b, int c)
{
	int	m;

	m = a;
	if (b < m)
		m = b;
	if (c < m)
		m = c;
	return (m);
}

void	free_map(t_bsq *b)
{
	int	i;

	if (!b->map)
		return ;
	i = 0;
	while (i < b->lines)
		free(b->map[i++]);
	free(b->map);
}

int	check_chars(t_bsq *b, char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != b->empt && line[i] != b->obs)
			return (0);
		i++;
	}
	return (1);
}

void	solve_bsq(t_bsq *b)
{
	int	**board;
	int	i;
	int	j;
	int	max;
	int	mx;
	int	my;

	board = malloc(b->lines * sizeof(int *));
	max = 0;
	mx = 0;
	my = 0;
	i = 0;
	while (i < b->lines)
	{
		board[i] = calloc(b->width, sizeof(int));
		j = 0;
		while (j < b->width)
		{
			if (b->map[i][j] == b->obs)
				board[i][j] = 0;
			else if (i == 0 || j == 0)
				board[i][j] = 1;
			else
				board[i][j] = min(board[i - 1][j], board[i][j - 1],
						board[i - 1][j - 1]) + 1;
			if (board[i][j] > max)
			{
				max = board[i][j];
				mx = j;
				my = i;
			}
			j++;
		}
		i++;
	}
	i = my - max + 1;
	while (i <= my)
	{
		j = mx - max + 1;
		while (j <= mx)
			b->map[i][j++] = b->full;
		i++;
	}
	i = 0;
	while (i < b->lines)
		free(board[i++]);
	free(board);
}

int	parse_header(t_bsq *b, FILE *f)
{
	int	ret;

	ret = fscanf(f, "%d%c%c%c%*c", &b->lines, &b->empt, &b->obs, &b->full);
	if (ret != 4 || b->lines <= 0)
		return (0);
	if (b->empt == b->obs || b->empt == b->full || b->obs == b->full)
		return (0);
	return (1);
}

int	parse_map(t_bsq *b, FILE *f)
{
	char	*line;
	size_t	cap;
	size_t	len;
	int		i;

	b->map = malloc(b->lines * sizeof(char *));
	i = 0;
	while (i < b->lines)
	{
		line = NULL;
		cap = 0;
		len = getline(&line, &cap, f);
		if (len <= 0)
			return (free(line), b->lines = i, 0);
		if (line[len - 1] == '\n')
			line[--len] = '\0';
		if (i == 0)
		{
			if (len < 1)
				return (free(line), b->lines = i, 0);
			b->width = len;
		}
		else if (len != b->width)
			return (free(line), b->lines = i, 0);
		if (!check_chars(b, line))
			return (free(line), b->lines = i, 0);
		b->map[i++] = line;
	}
	return (1);
}

void	start(FILE *f)
{
	t_bsq	b;
	int		i;

	b = (t_bsq){0};
	if (!parse_header(&b, f) || !parse_map(&b, f))
	{
		printf("Error: invalid map\n");
		free_map(&b);
		return ;
	}
	solve_bsq(&b);
	i = 0;
	while (i < b.lines)
	{
		fputs(b.map[i], stdout);
		fputs("\n", stdout);
		i++;
	}
	free_map(&b);
}

int	main(int ac, char **av)
{
	FILE	*f;

	if (ac > 2)
		return (printf("Error: too many arguments\n"), 1);
	if (ac == 2)
	{
		f = fopen(av[1], "r");
		if (!f)
			return (printf("Error: cannot open file\n"), 1);
		start(f);
		fclose(f);
	}
	else
		start(stdin);
	return (0);
}
