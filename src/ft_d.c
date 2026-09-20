/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_d.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 17:25:38 by joolibar          #+#    #+#             */
/*   Updated: 2024/09/05 16:21:42 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_d(int n, int *counter)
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
		ft_d(n / 10, counter);
	}
	digit = (n % 10) + '0';
	if (write(1, &digit, 1) != -1)
		(*counter)++;
}
