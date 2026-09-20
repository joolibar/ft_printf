/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_i.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 17:25:53 by joolibar          #+#    #+#             */
/*   Updated: 2024/09/04 15:20:45 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_i(int n, int *counter)
{
	int	digit;

	if (n == -2147483648)
	{
		if (write(1, "-2147483648", 11) != -1)
			(*counter) += 11;
		return ;
	}
	if (n < 0)
	{
		if (write(1, "-", 1) != -1)
			(*counter)++;
		n = -n;
	}
	if (n > 9)
	{
		ft_i(n / 10, counter);
	}
	digit = (n % 10) + '0';
	if (write(1, &digit, 1) != -1)
		(*counter)++;
}
