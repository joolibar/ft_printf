/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_specifier.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/31 16:21:47 by joolibar          #+#    #+#             */
/*   Updated: 2025/12/31 13:57:28 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_check_specifier(char specifier, va_list *args, int *counter)
{
	if (specifier == 'c')
		ft_c(va_arg(*args, int), counter);
	else if (specifier == 's')
		ft_s(va_arg(*args, char *), counter);
	else if (specifier == 'p')
		ft_p(va_arg(*args, unsigned long), counter);
	else if (specifier == 'd')
		ft_d(va_arg(*args, int), counter);
	else if (specifier == 'i')
		ft_i(va_arg(*args, int), counter);
	else if (specifier == 'u')
		ft_u(va_arg(*args, unsigned int), counter);
	else if (specifier == 'x')
		ft_x(va_arg(*args, unsigned int), counter);
	else if (specifier == 'X')
		ft_x_upper(va_arg(*args, unsigned int), counter);
	else if (specifier == '%')
	{
		write(1, "%", 1);
		(*counter)++;
	}
}
