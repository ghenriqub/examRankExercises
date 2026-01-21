#include <unistd.h>
#include <stdarg.h>

int	ft_strlen(const char *str)
{
	int i = 0;

	while (str[i])
		i++;
	return (i);
}

int	ft_nbrlen(long nbr)
{
	int	i = 0;

	while (nbr > 0)
	{
		nbr /= 10;
		i++;
	}
	return (i);
}

int	ft_hexlen(unsigned int nbr)
{
	int	i = 0;

	while (nbr > 0)
	{
		nbr /= 16;
		i++;
	}
	return (i);
}

void	ft_putstr(const char *str)
{
	if (!str)
		write (1, "(null)", 6);
	while (*str)
	{
		write (1, str, 1);
		str++;
	}
}

void	ft_putnbr(long nbr)
{
	if (nbr < 0)
	{
		write (1, "-", 1);
		nbr = -nbr;
	}
	if (nbr > 9)
		ft_putnbr(nbr / 10);
	write (1, &"0123456789"[nbr % 10], 1);
}

void	ft_puthex(unsigned int nbr)
{
	if (nbr > 15)
		ft_puthex(nbr / 16);
	write (1, &"0123456789abcdef"[nbr % 16], 1);
}

int	print_str(const char *str)
{
	ft_putstr(str);
	return (ft_strlen(str));
}

int	print_nbr(long nbr)
{
	ft_putnbr(nbr);
	return (ft_nbrlen(nbr));
}

int	print_hex(unsigned int hex)
{
	ft_puthex(hex);
	return (ft_hexlen(hex));
}

int	format(va_list args, const char *str)
{
	int i = 0;

	if (*str == 's')
		i += print_str(va_arg(args, char *));
	else if (*str == 'd')
		i += print_nbr(va_arg(args, int));
	else if (*str == 'x')
		i += print_hex(va_arg(args, unsigned int));
	return (i);
}

int	ft_printf(const char *str, ... )
{
	va_list	args;
	int		i = 0;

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
			write (1, str, 1);
			i++;
		}
		str++;
	}
	va_end(args);
	return (i);
}

#include <stdio.h>

int	main(void)
{
	ft_printf("Je m'appelle %s, j'ai %d ans et j'aime %x!\n", "Gabriel", 28, 35597552);
	printf("Je m'appelle %s, j'ai %d ans et j'aime %x!\n", "Gabriel", 28, 35597552);
}
