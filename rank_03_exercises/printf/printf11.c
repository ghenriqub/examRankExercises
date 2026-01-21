#include <unistd.h>
#include <stdarg.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

void	ft_putnbr(long nbr)
{
	if (nbr <= 0)
	{
		nbr = -nbr;
		write(1, "-", 1);
	}
	if (nbr > 9)
		ft_putnbr(nbr / 10);
	write (1, &"0123456789"[nbr % 10], 1);
}

void	ft_puthex(unsigned int hex)
{
	if (hex > 15)
		ft_puthex(hex / 16);
	write(1, &"0123456789abcdef"[hex % 16], 1);
}

int	print_str(char *str)
{
	int i = 0;

	if (!str)
	{
		write(1, "(null)", 6);
		return (6);
	}
	while (str[i])
		i++;
	while (*str)
		write(1, str++, 1);
	return (i);
}

int	print_nbr(long nbr)
{
	int i = 0;

	ft_putnbr(nbr);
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
	return(i);
}

int	print_hex(unsigned int hex)
{
	int i = 0;

	ft_puthex(hex);
	if (hex == 0)
		i++;
	while (hex)
	{
		hex /= 16;
		i++;
	}	
	return (i);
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
	va_list args;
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
	ft_printf("Basico\n");
	int lena = printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", "Gabriel", 28, 3477533215);
	int lenb = ft_printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", "Gabriel", 28, 3477533215);
	ft_printf("%d e %d\n", lena, lenb);

	ft_printf("MAX e NULL\n");
	lena = printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", NULL, 2147483648, -1);
	lenb = ft_printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", NULL, 2147483648, -1);
	ft_printf("%d e %d\n", lena, lenb);

	ft_printf("Sizes\n");
	lena = printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", "Gabriel", 28, 3477533215);
	lenb = ft_printf("Je m'appelle %s, j'ai %d ans et j'aime %x.\n", "Gabriel", 28, 3477533215);
	ft_printf("%d e %d\n", lena, lenb);
}