#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

int strlenc(char *str, char c)
{
	int i = 0;

	if (!str)
		return (0);
	while (str[i] && (str[i] != c))
		i++;
	return (i);
}

int havenl(char *str)
{
	while (*str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

char *ft_strncpy(char *dst, char *src, int n)
{
	int i = 0;

	while (src[i] && (i < n))
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}

char *ft_strjoin(char *s1, char *s2)
{
	int i = strlenc(s1, '\0');
	int j = strlenc(s2, '\0');
	int size = i + j + 1;

	if (!s1 && !s2)
		return (NULL);
	char *merge = malloc(sizeof(char) * size);
	if (!merge)
		return (NULL);
	if (s1)
		ft_strncpy(merge, s1, i);
	ft_strncpy(merge + i, s2, j);
	free(s1);
	return(merge);
}

char *get_line(char *buffer)
{
	int	i = strlenc(buffer, '\n');

	if (buffer[i] == '\n')
		i++;
	char *line = malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	ft_strncpy(line, buffer, i);
	return (line);
}

char *get_keep(char *buffer)
{
	int i = strlenc(buffer, '\0');
	int j = strlenc(buffer, '\n');
	int size = i - j + 1;

	if (!buffer[j])
	{
		free(buffer);
		return (NULL);
	}
	char *keep = malloc(sizeof(char) * size);
	if (!keep)
		return (NULL);
	j++;
	ft_strncpy(keep, buffer + j, size);
	free(buffer);
	return(keep);
}

/// @brief function that organizes and calls the output
/// @param fd is the file that will be read
/// @return the next line
char *get_next_line(int fd)
{
	static char *buffer;
	char		*line;
	char		str[BUFFER_SIZE + 1];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	str[0] = '\0';
	int bytes = 1;
	while (!havenl(str) && bytes != 0)
	{
		bytes = read(fd, str, BUFFER_SIZE);
		if (bytes == -1)
			return(NULL);
		str[bytes] = '\0';
		buffer = ft_strjoin(buffer, str);
	}
	line = get_line(buffer);
	buffer = get_keep(buffer);
	if (!line[0])
	{
		free(line);
		return (NULL);
	}
	return (line);
}

#include <stdio.h>

int main(void)
{
	int fd = open("teste.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	char *line = get_next_line(fd);

	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}
