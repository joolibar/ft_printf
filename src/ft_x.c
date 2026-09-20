/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_x.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 17:28:04 by joolibar          #+#    #+#             */
/*   Updated: 2024/09/05 16:30:24 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_x(unsigned int n, int *counter)
{
	char	*hex_digits;
	char	buffer[9];
	int		i;

	hex_digits = "0123456789abcdef";
	i = 0;
	if (n == 0)
	{
		if (write(1, "0", 1) != -1)
			(*counter)++;
		return ;
	}
	while (n > 0)
	{
		buffer[i] = hex_digits[n % 16];
		n /= 16;
		i++;
	}
	i--;
	while (i >= 0)
	{
		if (write(1, &buffer[i], 1) != -1)
			(*counter)++;
		i--;
	}
}
