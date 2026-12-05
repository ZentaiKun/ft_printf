/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zzouhri <zzouhri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:43:57 by zzouhri           #+#    #+#             */
/*   Updated: 2026/12/03 20:43:57 by zzouhri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>

int	ft_printf(const char *format, ...);
int	printformatting(char c, va_list *ptr);
int	ft_putchar(int c);
int	ft_putnbr(long ln);
int	ft_putstr(char *str);
int	ft_unsputnbr(unsigned long ln);
int	ft_putnbrhexaupper(unsigned long ln);
int	ft_putnbrhexalower(unsigned long ln);
int	ft_printptr(unsigned long ln);

#endif
