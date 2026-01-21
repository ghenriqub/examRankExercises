#include <stdarg.h>
#include <unistd.h>

// len
int	ft_strlen(char *str)
{
	int i = 0;
	
	while (str[i])

}

int	ft_nbrlen(long nbr)
{
	int i = 0;

	if (nbr <= 0)
	{
		nbr = -nbr;
		i++;
	}
	while (nbr)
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
	while (hex)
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
	if (nbr < )
}

void	puthex(unsigned int hex)
{

}

// print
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

int	printnbr(int nbr)
{
	putnbr(nbr);
	return (ft_nbrlen(nbr));
}

int	printhex(unsigned int hex)
{
	puthex(hex);
	return (ft_hexlen(hex));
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
	int i = 0;

	va_start(args, str);
	while(*str)
	{
		if (*str == '%')
		{
			str++;
			i += format(args, str);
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

#include <stdio.h>

int	main (void)
{
	printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", "Henrique", 28, 37756283);
	ft_printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", "Henrique", 28, 37756283);
}
