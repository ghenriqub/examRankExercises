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

int     parse(t_bsq *bsq, FILE *file)
{
    char    *h = NULL;
    size_t  cap = 0;
    ssize_t hl = getline(&h, &cap, file);
    int     k = 0;

    if (hl < 1)
        return (free(h), 0);
    if (h[hl - 1] == "\n")
        h[--hl] = '\0';
    while (h[k] >= '0' && h[k] <= '9')
        bsq->row = bsq->row * 10 + (h[k++] - '0');
    int ok = (k > 0 && hl - k == 3 && bsq->row >= 1);
    if (ok)
    {
        bsq->empt = h[k];
        bsq->obst = h[k + 1];
        bsq->full = h[k + 2];
        ok = (bsq->empt != bsq->obst && bsq->empt != bsq->full && bsq->obst != bsq->full);
    }
    free(h);
    if (!ok)
        return (0);
    bsq->map = calloc(bsq->row, sizeof(char *));
    for (int i = 0; i < bsq->row; i++)
    {
        size_t  c2 = 0;
        ssize_t n = getline(&bsq->map[i], &c2, file);
        if (n < 1 || bsq->map[i][n - 1] != '\n')
            return (0);
        bsq->map[i][--n] = '\0';
        if (i == 0)
            bsq->col = n;
        if (n != bsq->col || bsq->col )
    }
}

void    solve(BSQ *bsq)
{
    int **d = calloc(bsq->row, sizeof(int *));
    int best = 0, bi = 0, bj = 0;

    for (int i = 0; i < bsq->row; i++)
    {
        d[i] = calloc(bsq->col, sizeof(int));
        for (int j = 0; j < bsq->col; j++)
        {
            if (bsq->map[i][j] == bsq->obst)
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
            bsq->map[i][j] = bsq->full;
    for (int i = 0; i < bsq->row; i++)
        free(d[i]);
    free(d);
}

void    run(FILE *file)
{
    BSQ   bsq = {0};

    if (parse(&bsq, file))
    {
        solve(&bsq);
        for (int i = 0; i < bsq.lines; i++)
            printf("%s\n", bsq.map[i]);
    }
    else
        printf("Error: invalid map\n");
    if (bsq.map)
        for (int i = 0; i < bsq.lines; i++)
            free(bsq.map[i]);
    free(bsq.map);
}

int     main(int ac, char **av)
{
    if (ac < 2)
        return(run(stdin), 0);
    for (int i = 1; i < ac; i++)
    {
        FILE    *file = (fopen(av[i], "r"));
        if (!file)
            printf("Error: cannot open file\n");
        else
        {
            run(file);
            fclose(file);
        }
        if (i != ac - 1)
            printf("\n");
    }
    return (0);
}
