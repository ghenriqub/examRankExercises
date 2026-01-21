#include <unistd.h>
#include <stdarg.h>

int	lenstr(char *str)
{
	int	i = 0;

	while (str[i])
		i++;
	return (i);
}

int	lennbr(long nbr)
{
	int	i = 0;
	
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

int	lenhex(unsigned int hex)
{
	int	i = 0;

	if (hex == 0)
		return (1);
	while (hex > 0)
	{
		hex /= 16;
		i++;
	}
	return (hex);
}

void	ftputstr(char *str)
{
	while (*str)
		write (1, str++, 1);
}

void	ftputnbr(long nbr)
{
	if (nbr < 0)
	{
		write (1, "-", 1);
		nbr = -nbr;
	}
	if (nbr > 9)
		ftputnbr(nbr / 10);
	write (1, &"0123456789"[nbr % 10], 1);
}

void	ftputhex(unsigned int hex)
{
	if (hex > 15)
		ftputhex(hex / 16);
	write(1, &"0123456789abcdef"[hex % 16], 1);
}

int	printstr(char *str)
{
	if (!str)
	{
		ftputstr("(null)");
		return (6);
	}
	ftputstr(str);
	return (lenstr(str));
}

int	printnbr(int nbr)
{
	ftputnbr(nbr);
	return (lennbr(nbr));
}

int	printhex(unsigned int hex)
{
	ftputhex(hex);
	return (lenhex(hex));
}

int	format(va_list args, const char *str)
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
	int 	i = 0;

	va_start(args, str);
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			i += format(args, str);
		}
		else
		{
			i++;
			write (1, str, 1);
		}
		str++;
	}
	va_end(args);
	return (i);
}

#include <stdio.h>

int	main(void)
{
	int i = 2147483648;

	printf("Nome: %s, idade: %d, cor preferida: %x.\n", "Gabriel", i, 35444578662);
	ft_printf("Nome: %s, idade: %d, cor preferida: %x.\n", "Gabriel", i, 35444578662);
}
