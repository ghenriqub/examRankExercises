#include <unistd.h>
#include <stdarg.h>

int	ft_strlen(char *str)
{
	int i = 0;

	while (str[i])
		i++;
	return (i);
}

int	ft_nbrlen(int nbr)
{
	int i = 0;
	while (nbr > 0)
	{
		i++;
		nbr /= 10;
	}
	return (i);
}

int	ft_hexlen(int hex)
{
	int i = 0;
	while (hex > 0)
	{
		i++;
		hex /= 16;
	}
	return (i);
}

void	ft_putstr(char *str)
{
	if (!str)
		write (1, "(null)", 6);
	while (*str)
		write (1, str++, 1);
}

void	ft_putnbr(long nbr)
{
	if (nbr < 0)
	{
		write (1, "-", 1);
		nbr = -nbr;
	}
	if (nbr > 9)
		ft_putnbr (nbr / 10);
	write (1, &"0123456789"[nbr % 10], 1);
}

void	ft_puthex(unsigned int hex)
{
	if (hex > 15)
		ft_puthex(hex / 16);
	write (1, &"0123456789abcdef"[hex % 16], 1);
}

int	print_str(char *str)
{
	ft_putstr(str);
	return (ft_strlen(str));
}

int	print_nbr(int nbr)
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
	int	i = 0;
	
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
	va_end (args);
	return (i);
}

#include <stdio.h>

int	main(void)
{
	printf("Je m'apelle %s, j'ai %d ans, et j'aime %x.\n", "Gabriel", 28, 3735928559);
	ft_printf("Je m'apelle %s, j'ai %d ans, et j'aime %x.\n", "Gabriel", 28, 3735928559);
}
