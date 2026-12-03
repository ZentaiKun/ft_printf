/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printhelpers1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zzouhri <zzouhri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:45:27 by zzouhri           #+#    #+#             */
/*   Updated: 2026/12/03 20:45:27 by zzouhri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putchar(int c)
{
	return (write(1, &c, 1));
}

int	ft_putnbr(long ln)
{
	ssize_t	count;
	ssize_t	returnval;

	count = 0;
	if (ln < 0)
	{
		if (ft_putchar('-') == -1)
			return (-1);
		count++;
		ln = ln * (-1);
	}
	if (ln >= 10)
	{
		returnval = ft_putnbr(ln / 10);
		if (returnval == -1)
			return (-1);
		count = count + returnval;
	}
	if (ft_putchar(ln % 10 + '0') == -1)
		return (-1);
	count++;
	return (count);
}

int	ft_putstr(char *str)
{
	size_t	i;

	i = 0;
	if (!str)
	{
		if (write(1, "(null)", 6) != 6)
			return (-1);
		return (6);
	}
	while (str[i])
	{
		if (ft_putchar(str[i]) == -1)
			return (-1);
		i++;
	}
	return (i);
}

int	ft_unsputnbr(unsigned long ln)
{
	ssize_t	count;
	ssize_t	returnval;

	count = 0;
	if (ln >= 10)
	{
		returnval = ft_unsputnbr(ln / 10);
		if (returnval == -1)
			return (-1);
		count = count + returnval;
	}
	if (ft_putchar(ln % 10 + '0') == -1)
		return (-1);
	count++;
	return (count);
}
