#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 1
#endif

int	have_newline(char *s)
{
	while (*s)
	{
		if (*s == '\n')
			return (1);
		s++;
	}
	return (0);
}

int	strlen_mod(char *s, char c)
{
	int	i = 0;
	if (!s)
		return (0);
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

char	*ft_strncpy(char *dst, char *src, int n)
{
	int i = 0;
	while (src[i] && i < n)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}

char	*ft_strjoin(char *s1, char *s2)
{
	int	i = strlen_mod(s1, '\0');
	int	j = strlen_mod(s2, '\0');
	int	size = i + j + 1;

	if (!s1 && !s2)
		return (NULL);
	char	*str = malloc(sizeof(char) * size);
	if (!str)
		return (NULL);
	if (s1)
		ft_strncpy(str, s1, i);
	ft_strncpy(str + i, s2, j);
	return (free(s1), str);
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
	char		curr[BUFFER_SIZE + 1];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	curr[0] = '\0';
	int	bytes = 1;
	while (!have_newline(curr) && bytes != 0)
	{
		bytes = read(fd, curr, BUFFER_SIZE);
		if (bytes == -1)
			return (NULL);
		curr[bytes] = '\0';
		buffer = ft_strjoin(buffer, curr);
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
