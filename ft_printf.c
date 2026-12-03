/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zzouhri <zzouhri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:43:45 by zzouhri           #+#    #+#             */
/*   Updated: 2026/12/03 20:43:45 by zzouhri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	printformatting(char c, va_list *ptr)
{
	if (c == 'c')
	{
		return (ft_putchar((char)va_arg(*ptr, int)));
	}
	else if (c == 'd' || c == 'i')
	{
		return (ft_putnbr(va_arg(*ptr, int)));
	}
	else if (c == 's')
		return (ft_putstr(va_arg(*ptr, char *)));
	else if (c == 'p')
		return (ft_printptr((unsigned long)va_arg(*ptr, void *)));
	else if (c == 'u')
		return (ft_unsputnbr(va_arg(*ptr, unsigned int)));
	else if (c == 'X')
		return (ft_putnbrhexaupper(va_arg(*ptr, unsigned int)));
	else if (c == 'x')
		return (ft_putnbrhexalower(va_arg(*ptr, unsigned int)));
	else if (c == '%')
		return (ft_putchar('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	int		count;
	int		returnvalue;
	va_list	arg_ptr;

	if (!format)
		return (-1);
	va_start(arg_ptr, format);
	count = 0;
	while (*format)
	{
		if (*format == '%')
			returnvalue = printformatting(*(++format), &arg_ptr);
		else
			returnvalue = ft_putchar(*format);
		if (returnvalue == -1)
		{
			va_end(arg_ptr);
			return (-1);
		}
		count = count + returnvalue;
		if (*format)
			format++;
	}
	va_end(arg_ptr);
	return (count);
}
