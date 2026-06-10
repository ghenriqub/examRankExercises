#include <stdio.h>
#include <stdlib.h>

typedef struct { int lines, w; char e, o, f; char **m; } t;

int min(int a, int b, int c)
{
	if (b < a) a = b;
	if (c < a) a = c;
	return a;
}

void freem(t *b)
{
	if (!b->m) return;
	for (int i = 0; i < b->lines; i++) free(b->m[i]);
	free(b->m);
}

void solve(t *b)
{
	int **d = malloc(b->lines * sizeof(int *));
	int best = 0, mx = 0, my = 0;
	for (int i = 0; i < b->lines; i++) {
		d[i] = calloc(b->w, sizeof(int));
		for (int j = 0; j < b->w; j++) {
			if (b->m[i][j] == b->o)      d[i][j] = 0;
			else if (!i || !j)           d[i][j] = 1;
			else d[i][j] = min(d[i-1][j], d[i][j-1], d[i-1][j-1]) + 1;
			if (d[i][j] > best) { best = d[i][j]; mx = j; my = i; }
		}
	}
	for (int i = my - best + 1; i <= my; i++)
		for (int j = mx - best + 1; j <= mx; j++)
			b->m[i][j] = b->f;
	for (int i = 0; i < b->lines; i++) free(d[i]);
	free(d);
}

int parse(t *b, FILE *fp)
{
	/* %*c come UM char (o '\n' do header). '\n' no formato comeria espacos. */
	if (fscanf(fp, "%d%c%c%c%*c", &b->lines, &b->e, &b->o, &b->f) != 4
		|| b->lines <= 0 || b->e == b->o || b->e == b->f || b->o == b->f)
		return 0;
	b->m = malloc(b->lines * sizeof(char *));
	for (int i = 0; i < b->lines; i++) {
		char *l = NULL; size_t c = 0;
		ssize_t n = getline(&l, &c, fp);
		if (n > 0 && l[n-1] == '\n') l[--n] = 0;
		if (n < 1 || (i && n != b->w)) return (free(l), b->lines = i, 0);
		for (int j = 0; j < n; j++)
			if (l[j] != b->e && l[j] != b->o)
				return (free(l), b->lines = i, 0);
		b->w = n;
		b->m[i] = l;
	}
	return 1;
}

void start(FILE *fp)
{
	t b = {0};
	if (!parse(&b, fp))
		return (void)(printf("Error: invalid map\n"), freem(&b));
	solve(&b);
	for (int i = 0; i < b.lines; i++) printf("%s\n", b.m[i]);
	freem(&b);
}

int main(int ac, char **av)
{
	FILE *fp = stdin;
	if (ac == 2 && !(fp = fopen(av[1], "r")))
		return (printf("Error: cannot open file\n"), 1);
	start(fp);
	if (ac == 2) fclose(fp);
	return 0;
}
