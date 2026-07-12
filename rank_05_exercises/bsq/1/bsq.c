#include "bsq.h"

void    free_map(BSQ *b)
{
    for (int i = 0; i < b->lns; i++)
        free(b->map[i]);
    free(b->map);
}

int     min3(int a, int b, int c)
{
    int m = a;
    if (b < m)
        m = b;
    if (c < m)
        m = c;
    return (m);
}

int     parse(BSQ *b, FILE *f)
{
    // next phase
}

void    solve(BSQ *b)
{
    int **board = malloc(b->lns * sizeof(int*));
    int max = 0, mi = 0, mj = 0;

    for (int i = 0; i < b->lns; i++)
    {
        board[i] = calloc(b->cols, sizeof(int));
        for (int j = 0; j < b->cols; j++)
        {
            if (b->map[i][j] == b->obst)
                board[i][j] = 0;
            else if (i == 0 || j == 0)
                board[i][j] == 1;
            else
                board[i][j] = min3(board[i][j-1], board[i-1][j], board[i-1][j-1] + 1);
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
    for (int i = 0; i < b->lns; i++)
        free(board[i]);
    free(board);
}

void    run(FILE *f)
{
    BSQ b = {0};

    if (parse(&b, &f))
    {
        solve(&b);
        for (int i = 0; i < b.lns; i++)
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
    return 0;
}
