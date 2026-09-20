/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 20:29:17 by joolibar          #+#    #+#             */
/*   Updated: 2026/08/18 02:09:24 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		counter;

	if (!format)
		return (-1);
	i = 0;
	counter = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			i++;
			ft_check_specifier(format[i], &args, &counter);
		}
		else if (format[i] != '%')
		{
			if (write(1, &format[i], 1) != -1)
				counter++;
		}
		i++;
	}
	va_end(args);
	return (counter);
}
