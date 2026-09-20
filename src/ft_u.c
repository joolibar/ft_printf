/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_u.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 17:27:36 by joolibar          #+#    #+#             */
/*   Updated: 2024/09/04 15:39:13 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_u(unsigned int n, int *counter)
{
	int	digit;

	if (n > 9)
	{
		ft_u(n / 10, counter);
	}
	digit = (n % 10) + '0';
	if (write(1, &digit, 1) != -1)
		(*counter)++;
}
