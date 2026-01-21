#include <unistd.h>
#include <stdarg.h>

// lens
int	ft_strlen(char *str)
{
	int i = 0;

	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

int	ft_nbrlen(long nbr)
{
	int i = 0;

	if (nbr <= 0)
	{
		nbr = -nbr;
		i++;
	}
	while (nbr > 0)
	{
		nbr /= 10;
		i++;
	}
	return (i);
}

int ft_hexlen(unsigned int hex)
{
	int i = 0;

	if (hex == 0)
		return (1);
	while (hex > 0)
	{
		hex /= 16;
		i++;
	}
	return (i);
}

// puts
void	putstr(char *str)
{
	while (*str)
		write (1, str++, 1);
}

void	putnbr(long nbr)
{
	if (nbr < 0)
	{
		nbr = -nbr;
		write (1, "-", 1);
	}
	if (nbr > 9)
		putnbr(nbr / 10);
	write(1, &"0123456789"[nbr % 10], 1);
}

void	puthex(unsigned int hex)
{
	if (hex > 15)
		puthex(hex / 16);
	write (1, &"0123456789abcdef"[hex % 16], 1);
}

// prints
int	printstr(char *str)
{
	if (!str)
	{
		putstr("(null)");
		return (6);
	}
	putstr(str);
	return (ft_strlen(str));
}

int printnbr(int nbr)
{
	putnbr(nbr);
	return (ft_nbrlen(nbr));
}

int printhex(unsigned int hex)
{
	puthex(hex);
	return (ft_hexlen(hex));
}

int	formato(va_list args, const char *str)
{
	int i = 0;

	if (*str == 's')
		i += printstr(va_arg(args, char *));
	else if (*str == 'd')
		i += printnbr(va_arg(args, int));
	else if (*str == 'x')
		i += printhex(va_arg(args, unsigned int));
	return (i);
}

int	ft_printf(const char *str, ... )
{
	va_list	args;
	int i = 0;

	va_start(args, str);
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			i += formato(args, str);
		}
		else
		{
			write (1, str, 1);
			i++;
		}
		str++;
	}
	va_end(args);
	return (i);
}
/*
#include <stdio.h>

int main (void)
{
	ft_printf("Meu nome e %s, %d, %x.\n", "gabriel", 28, 3445788862);
	printf("Meu nome e %s, %d, %x.\n", "gabriel", 28, 3445788862);
}
*/