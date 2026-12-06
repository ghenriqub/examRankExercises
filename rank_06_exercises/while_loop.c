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
			if (c < 0)
                continue;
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
