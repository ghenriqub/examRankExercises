#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h> // teste

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 1
#endif

int	have_newline(char *str)
{
	while (*str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

int	strlen_mod(char *str, char c)
{
	int i = 0;
	if (!str)
		return (0);
	while (str[i] && str[i] != c)
		i++;
	return (i);
}

char	*ft_strncpy(char *dest, char *src, int n)
{
	int i = 0;
	while (src[i] && i < n)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*ft_strjoin(char *prev, char *next)
{
	int	i = strlen_mod(prev, '\0');
	int	j = strlen_mod(next, '\0');
	int size = i + j + 1;

	if (!prev && !next)
		return (NULL);
	char	*merge = malloc(sizeof(char) * size);
	if (!merge)
		return (NULL);
	if (prev)
		ft_strncpy(merge, prev, i);
	ft_strncpy(merge + i, next, j);
	return (free(prev), merge);
}

char	*get_line(char *buffer)
{
	int	j = strlen_mod(buffer, '\n');

	if (buffer[j] == '\n')
		j++;
	char	*line = malloc(sizeof(char) * (j + 1));
	if (!line)
		return (NULL);
	ft_strncpy(line, buffer, j);
	return (line);
}

char	*get_keep(char *buffer)
{
	int	i = strlen_mod(buffer, '\n');
	int	size = strlen_mod(buffer + i, '\0');

	if (!buffer || !buffer[i])
		return (free(buffer), NULL);
	i++;
	char	*keep = malloc(sizeof(char) * (size + 1));
	if (!keep)
		return (NULL);
	ft_strncpy(keep, buffer + i, size);
	keep[size] = '\0';
	return (free(buffer), keep);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;
	char		atual[BUFFER_SIZE + 1];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	atual[0] = '\0';
	int bytes = 1;
	while (!have_newline(atual) && bytes != 0)
	{
		bytes = read(fd, atual, BUFFER_SIZE);
		if (bytes == -1)
			return (NULL);
		atual[bytes] = '\0';
		buffer = ft_strjoin(buffer, atual);
		if (!buffer)
    		return (NULL);
	}
	line = get_line(buffer);
	buffer = get_keep(buffer);
	if (!line[0])
		return (free(line), free(buffer), NULL);
	return (line);
}

int main(void)
{
	int fd = open("test.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	char *line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free (line);
		line = get_next_line(fd);
	}
	close (fd);
}
