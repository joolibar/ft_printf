/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 19:05:02 by joolibar          #+#    #+#             */
/*   Updated: 2025/12/31 13:53:34 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int		ft_printf(const char *format, ...);
void	ft_check_specifier(char specifier, va_list *args, int *counter);
void	ft_c(char c, int *counter);
void	ft_d(int n, int *counter);
void	ft_i(int n, int *counter);
void	ft_p(unsigned long p, int *counter);
void	ft_s(char *str, int *counter);
void	ft_u(unsigned int n, int *counter);
void	ft_x(unsigned int n, int *counter);
void	ft_x_upper(unsigned int n, int *counter);

#endif
