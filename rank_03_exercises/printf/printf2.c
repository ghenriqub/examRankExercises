#include <unistd.h>
#include <stdarg.h>
#include <stdio.h> //teste

int	ft_strlen(char *str)
{
	int i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_nbrlen(long nbr)
{
	int i = 0;
	if (nbr <= 0)
	{
		i++;
		nbr = -nbr;
	}
	while (nbr > 0)
	{
		nbr /= 10;
		i++;
	}
	return (i);
}

int	ft_hexlen(unsigned int hex)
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

void	ft_putstr(char *str)
{
	if (!str)
		write (1, "(null)", 6);
	else
		while (*str)
			write(1, str++, 1);
}

void	ft_putnbr(long nbr)
{
	if (nbr < 0)
	{
		nbr = -nbr;
		write (1, "-", 1);
	}
	if (nbr > 9)
		ft_putnbr(nbr / 10);
	write(1, &"0123456789"[nbr % 10], 1);
}

void	ft_puthex(unsigned int nbr)
{
	if (nbr > 15)
		ft_puthex(nbr / 16);
	write(1, &"0123456789abcdef"[nbr % 16], 1);
}

int	print_str(char *str)
{
	ft_putstr(str);
	return(ft_strlen(str));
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

int	ft_formats(va_list args, const char *str)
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

	va_start(args, str);
	int	i = 0;
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			i += ft_formats(args, str);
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

int	main(void)
{
	ft_printf("str: %s | int: %d | hex: %x\n", "Henrique", -2147483648, 3735928559u);
	printf("str: %s | int: %d | hex: %x\n", "Henrique", -2147483648, 3735928559u);
}