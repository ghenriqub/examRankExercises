#include "bsq.h"

int     min3(int a, int b, int c)
{
    int m = a;
    if (b < m)
        m = b;
    if (c < m)
        m = c;
    return (m);
}

void    free_map(BSQ *b)
{
    if (!b->map)
        return;
    for (int i = 0; i < b->lines; i++)
        free(b->map[i]);
    free(b->map);
}

int     parse(BSQ *b, FILE *f)
{
    int ret = fscanf(f, "%d%c%c%c\n", &b->lines, &b->empt, &b->obst, &b->full);
    if (ret != 4 || b->lines <= 0)
    {
        b->lines = 0;
        return 0;
    }
    if (b->empt == b->obst || b->empt == b->full || b->obst == b->full)
    {
        b->lines = 0;
        return 0;
    }
    b->map = calloc(b->lines, sizeof(char *));
    for (int i = 0; i < b->lines; i++)
    {
        char        *line = NULL;
        size_t      cap = 0;
        size_t      len = getline(&line, &cap, f);

        if (len <= 0)
        {
            free(line);
            b->lines = i;
            return 0;
        }
        if (line[len - 1] == '\n')
            line[--len] = '\0';
        if (i == 0)
            b->cols = len;
        else if (len != b->cols)
        {
            free(line);
            b->lines = i;
            return 0;
        }
        b->map[i] = line;
    }
    return 1;
}

void    solve(BSQ *b)
{
    int **board = malloc(b->lines * sizeof(int*));
    int max = 0, mi = 0, mj = 0;

    for (int i = 0; i < b->lines; i++)
    {
        board[i] = calloc(b->cols, sizeof(int));
        for (int j = 0; j < b->cols; j++)
        {
            if (b->map[i][j] == b->obst)
                board[i][j] = 0;
            else if (i == 0 || j == 0)
                board[i][j] = 1;
            else
                board[i][j] = 1 + min3(board[i-1][j], board[i][j-1], board[i-1][j-1]);
            if (board[i][j] > max)
            {
                max = board[i][j];
                mi = i;
                mj = j;
            }
        }
    }
    for (int i = mi - max + 1; i <= mi; i++)
        for (int j = mj - max + 1; j <= mj; j++)
            b->map[i][j] = b->full;
    for (int i = 0; i < b->lines; i++)
        free(board[i]);
    free(board);
}

void    run(FILE *f)
{
    BSQ b = {0};

    if (parse(&b, f))
    {
        solve(&b);
        for (int i = 0; i < b.lines; i++)
            printf("%s\n", b.map[i]);
    }
    else
        printf("Error: invalid map\n");
    free_map(&b);
}

int     main(int ac, char **av)
{
    if (ac < 2)
        return (run(stdin), 0);
    for (int i = 1; i < ac; i++)
    {
        FILE    *f = fopen(av[i], "r");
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