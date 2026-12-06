1 - Copy main.c into mini_serv.c
2 - Erase errno.h and netdb.h
3 - Remove extract_message and str_join
4 - Add stdio.h, stdlib.h, sys/select.h into the libraries list
5 - Add the global variables
    int     sockfd, maxfd, next_id;
    int     ids[FD_SETSIZE], lens[FD_SETSIZE];
    char    lines[FD_SETSIZE][10000];
    char    rbuf[4096], wbuf[10100];
    fd_set  all, rfds, wfds;
6 - Add the functions fatal and send_all
    void    fatal(char *s)
    {
        write(2, s, strlen(s));
        exit(1);
    }
    void    send_all(int except, char *s)
    {
        for (int fd = 0; fd <= maxfd; fd++)
            if (FD_ISSET(fd, &wfds) && fd != except)
                send(fd, s, strlen(s), 0);
    }
7 - Adjust the main function:
    - Add int ac, char **av
    - if (ac != 2)
        fatal("Wrong number of arguments\n");
8 - For each printf + exit(0) -> change it to fatal("Fatal error\n")
9 - htons(8088) -> htons(atoi(av[1]));
10 - Change the (listen(sockfd, 10)) to (listen(sockfd, 128))
11 - Remove connfd, len, cli and the final accept
12 - Loop:
    FD_ZERO(&all); FD_SET(sockfd, &all); maxfd = sockfd;
    while (1) {
        rfds = wfds = all;
        if (select(maxfd + 1, &rfds, &wfds, 0, 0) < 0) continue;
        for (int fd = 0; fd <= maxfd; fd++)
        {
            if (!FD_ISSET(fd, &rfds)) continue;
            if (fd == sockfd)
            {
                int c = accept(sockfd, 0, 0);
                if (c < 0) continue;
                if (c > maxfd) maxfd = c;
                ids[c] = next_id++; lens[c] = 0;
                FD_SET(c, &all);
                sprintf(wbuf, "server: client %d just arrived\n", ids[c]);
                send_all(c, wbuf);
                continue;
            }
            int n = recv(fd, rbuf, sizeof(rbuf), 0);
            if (n <= 0)
            {
                sprintf(wbuf, "server: client %d just left\n", ids[fd]);
                send_all(fd, wbuf);
                FD_CLR(fd, &all); close(fd);
                continue;
            }
            for (int i = 0; i < n; i++)
            {
                lines[fd][lens[fd]++] = rbuf[i];
                if (rbuf[i] == '\n' || lens[fd] == 9999)
                {
                    lines[fd][lens[fd]] = 0;
                    sprintf(wbuf, "client %d: %s", ids[fd], lines[fd]);
                    send_all(fd, wbuf);
                    lens[fd] = 0;
                }
            }
        }
    }

