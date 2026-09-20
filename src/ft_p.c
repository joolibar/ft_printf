/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_p.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 17:25:07 by joolibar          #+#    #+#             */
/*   Updated: 2024/09/05 18:01:26 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static void	print_hex(unsigned long p, int *counter)
{
	char	*hex_digits;
	char	buffer[20];
	int		i;

	hex_digits = "0123456789abcdef";
	i = 0;
	while (p > 0)
	{
		buffer[i] = hex_digits[p % 16];
		p /= 16;
		i++;
	}
	if (write(1, "0x", 2) != -1)
		(*counter) += 2;
	while (i > 0)
	{
		i--;
		if (write(1, &buffer[i], 1) != -1)
			(*counter)++;
	}
}

void	ft_p(unsigned long p, int *counter)
{
	if (p == 0)
	{
		if (write(1, "(nil)", 5) != -1)
			(*counter) += 5;
		return ;
	}
	print_hex(p, counter);
}
