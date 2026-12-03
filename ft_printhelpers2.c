/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printhelpers2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zzouhri <zzouhri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:45:34 by zzouhri           #+#    #+#             */
/*   Updated: 2026/12/03 20:45:34 by zzouhri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putnbrhexaupper(unsigned long ln)
{
	char	*hexa;
	ssize_t	returnvalue;
	ssize_t	counter;

	counter = 0;
	hexa = "0123456789ABCDEF";
	if (ln >= 16)
	{
		returnvalue = ft_putnbrhexaupper(ln / 16);
		if (returnvalue == -1)
			return (-1);
		counter = counter + returnvalue;
	}
	if (ft_putchar(hexa[ln % 16]) == -1)
		return (-1);
	counter++;
	return (counter);
}

int	ft_putnbrhexalower(unsigned long ln)
{
	char	*hexa;
	ssize_t	returnvalue;
	ssize_t	counter;

	counter = 0;
	hexa = "0123456789abcdef";
	if (ln >= 16)
	{
		returnvalue = ft_putnbrhexalower(ln / 16);
		if (returnvalue == -1)
			return (-1);
		counter = counter + returnvalue;
	}
	if (ft_putchar(hexa[ln % 16]) == -1)
		return (-1);
	counter++;
	return (counter);
}

int	ft_printptr(unsigned long ln)
{
	ssize_t	returnvalue;
	ssize_t	counter;

	if (!ln)
		return (ft_putstr("(nil)"));
	returnvalue = ft_putstr("0x");
	if (returnvalue == -1)
		return (-1);
	counter = returnvalue;
	returnvalue = ft_putnbrhexalower(ln);
	if (returnvalue == -1)
		return (-1);
	counter = counter + returnvalue;
	return (counter);
}
