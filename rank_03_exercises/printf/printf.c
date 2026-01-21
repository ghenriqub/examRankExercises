#include <unistd.h>
#include <stdarg.h>
#include <stdio.h>
#include <limits.h>

int	ft_strlen(char *s)
{
	int i = 0;
	while (s[i])
		i++;
	return (i);
}

int	ft_nbrlen(long n)
{
	int i = 0;
	if (n <= 0)
	{
		n = -n;
		i++;
	}
	while (n)
	{
		n /= 10;
		i++;
	}
	return (i);
}

int	ft_hexlen(unsigned int n)
{
	int i = 0;
	if (n == 0)
		return (1);
	while (n)
	{
		n /= 16;
		i++;
	}
	return (i);
}

void	ft_putstr(char *s)
{
	if (!s)
		write (1, "(null)", 6);
	else
		while (*s)
			write(1, s++, 1);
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

void	ft_puthex(unsigned int n)
{
	if (n > 15)
		ft_puthex(n / 16);
	write(1, &"0123456789abcdef"[n % 16], 1);
}

int	print_str(char *s)
{
	int i = 0;
	ft_putstr(s);
	return (ft_strlen(s));
}

int	print_nbr(int n)
{
	ft_putnbr(n);
	return (ft_nbrlen(n));
}

int	print_hex(unsigned int hex)
{
	ft_puthex(hex);
	return (ft_hexlen(hex));
}

int	ft_formats(va_list args, const char *s)
{
	int i = 0;
	if (*s == 's')
		i += print_str(va_arg(args, char *));
	else if (*s == 'd')
		i += print_nbr(va_arg(args, int));
	else if (*s == 'x')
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
			write(1, str, 1);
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
	return (0);
}
