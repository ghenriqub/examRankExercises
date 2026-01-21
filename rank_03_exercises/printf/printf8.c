#include <unistd.h>
#include <stdarg.h>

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

int	ft_hexlen(unsigned int hex)
{
	int i = 0;

	if (hex == 0)
		return (1);
	while (hex > 0)
	{
		hex /= 16;
		i++;
	}
	return (hex);
}

void	ft_putstr(char *str)
{
	while (*str)
		write (1, str++, 1);
}

void	ft_putnbr(long nbr)
{
	if (nbr < 0)
	{
		nbr = -nbr;
		ft_putstr("-");
	}
	if (nbr > 9)
		ft_putnbr(nbr / 10);
	write (1, &"0123456789"[nbr % 10], 1);
}

void	ft_puthex(unsigned int hex)
{
	if (hex > 15)
		ft_puthex(hex / 16);
	write (1, &"0123456789abcdef"[hex % 16], 1);
}

int print_str(char *str)
{
	if (!str)
	{
		ft_putstr("(null)");
		return (6);
	}
	ft_putstr(str);
	return (ft_strlen(str));
}

int	print_nbr(int nbr)
{
	ft_putnbr(nbr);
	return(ft_nbrlen(nbr));
}

int	print_hex(unsigned int hex)
{
	ft_puthex(hex);
	return(ft_hexlen(hex));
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
	int i = 0;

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
			write(1, str, 1);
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
	printf("%s %d %x\n", "Gabriel", 2147483648, 377568842);
	ft_printf("%s %d %x\n", "Gabriel", 2147483648, 377568842);
}