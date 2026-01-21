#include <unistd.h>
#include <stdarg.h>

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

int ft_nbrlen(int nbr)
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

int	ft_strlen(char *str)
{
	int i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_puthex(unsigned int hex)
{
	if (hex > 15)
		ft_puthex(hex / 16);
	write (1, &"0123456789abcdef"[hex % 16], 1);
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

void	ft_putstr (char *str)
{
	if (!str)
		write (1, "(null)", 6);
	else
		while (*str)
			write (1, str++, 1);
}

int print_hex(unsigned int hex)
{
	ft_puthex(hex);
	return(ft_hexlen(hex));	
}

int print_nbr(int nbr)
{
	ft_putnbr(nbr);
	return(ft_nbrlen(nbr));	
}

int print_str(char *str)
{
	ft_putstr(str);
	return(ft_strlen(str));	
}

int	ft_format(va_list args, const char *str)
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

	va_start (args, str);
	int i = 0;
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			i += ft_format(args, str);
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
	ft_printf("Oi me chamo %s, tenho %d anos de idade e %x.\n", "Henrique", 28, 3735928559);
	printf("Oi me chamo %s, tenho %d anos de idade e %x.\n", "Henrique", 28, 3735928559);
}
