#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

int     sockfd, maxfd, next_id;
int     ids[FD_SETSIZE], lens[FD_SETSIZE];
char    lines[FD_SETSIZE][10000];
char    rbuf[4096], wbuf[10100];
fd_set  all, rfds, wfds;

void    fatal(char *s)
{
    write(2, s, strlen(s));
    exit(0);
}

void    send_all(int except, char *s)
{
    for (int fd = 0; fd <= maxfd; fd++)
        if (FD_ISSET(fd, &wfds) && fd != except)
            send(fd, s, strlen(s), 0;)
}

int main()
{
  int sockfd, connfd, len;
  struct sockaddr_in servaddr, cli;

  // socket create and verification
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1)
  {
    printf("socket creation failed...\n");
    exit(0);
  }
  else
    printf("Socket successfully created..\n");
  bzero(&servaddr, sizeof(servaddr));

  // assign IP, PORT
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(2130706433); // 127.0.0.1
  servaddr.sin_port = htons(8081);

  // Binding newly created socket to given IP and verification
  if ((bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr))) != 0)
  {
    printf("socket bind failed...\n");
    exit(0);
  }
  else
    printf("Socket successfully binded..\n");
  if (listen(sockfd, 10) != 0)
  {
    printf("cannot listen\n");
    exit(0);
  }
  len = sizeof(cli);
  connfd = accept(sockfd, (struct sockaddr *)&cli, &len);
  if (connfd < 0)
  {
    printf("server acccept failed...\n");
    exit(0);
  }
  else
    printf("server acccept the client...\n");
}
