/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tester.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lgertrud <lgertrud@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 15:39:36 by lgertrud          #+#    #+#             */
/*   Updated: 2025/04/18 16:59:46 by lgertrud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
//#include "ft_printf.h"

int main()
{
	int integer = 42;
	char *string = "Escola";
	char null_string = {'\0'};
	unsigned int ano = 2013;
	int negative = -42;
	int lenPF = 0;
	int lenFT = 0;
	
	printf("//////printf////\n");
	printf("printando inteiros: %d\n", integer);
	printf("printando string: %s\n", string);
	int len = printf("%s", null_string);
	printf("printando string com aspas vazias: %s\n", "");
	printf("printando unsigned int: %u\n", ano);
	printf("printando 42 em hexadecimal: %X\n", integer);
	printf("printando 42 em hexadecimal minusculo: %x\n", integer);
	printf("printando negativos decimal: %d\n", negative);
	printf("printando negativos hexadecimal: %X\n", negative);
	printf("printando negativos hexadecimal minusculo: %x\n",negative);
	printf("printando negativos unsigned int: %u\n",negative);
	printf("printando endereco de ponteiro: %p\n", string);
	printf("printando %%\n\n\n");
	
	ft_printf("//////ft_printf////\n");
	ft_printf("printando inteiros: %d\n", integer);
	ft_printf("printando string: %s\n", string);
	ft_printf("printando string null: %s\n", null_string);
	ft_printf("printando string com aspas vazias: %s\n", "");
	ft_printf("printando unsigned int: %u\n", ano);
	ft_printf("printando 42 em hexadecimal: %X\n", integer);
	ft_printf("printando 42 em hexadecimal minusculo: %x\n", integer);
	ft_printf("printando negativos decimal: %d\n", negative);
	ft_printf("printando negativos hexadecimal: %X\n", negative);
	ft_printf("printando negativos hexadecimal minusculo: %x\n",negative);
	ft_printf("printando negativos unsigned int: %u\n",negative);
	ft_printf("printando endereco de ponteiro: %p\n",string);
	ft_printf("printando %%\n\n\n");

	printf("/////frases com variados argumentos + retorno/////////\n");
	lenPF = printf("printf: A %s %d foi fundada em %d, o numero %d em hexadecimal e %x\n", string, integer, ano, integer, integer);
	lenFT = ft_printf("ft_printf: A %s %d foi fundada em %d, o numero %d em hexadecimal e %x", string, integer, ano, integer, integer);
	printf("\nRetorno printf: %d\nRetorno Ft_printf: %d", lenPF, lenFT - 2);
	
	printf("\n %d", len);
}

