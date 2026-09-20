/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_x_upper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 17:28:20 by joolibar          #+#    #+#             */
/*   Updated: 2024/09/05 16:35:35 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_x_upper(unsigned int n, int *counter)
{
	char	*hex_digits;
	char	buffer[9];
	int		i;

	hex_digits = "0123456789ABCDEF";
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
