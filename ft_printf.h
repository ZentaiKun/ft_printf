#ifndef FT_PRINTF_H
#define FT_PRINTF_H

#include <unistd.h>
#include <stdarg.h>

int printf(const char  *format,...);
int ft_putchar(int c);
int	ft_putnbr(long ln);
int ft_putstr(char *str);
int	ft_unsputnbr(unsigned long ln);
int ft_putnbrhexaupper(unsigned long ln);
int ft_putnbrhexalower(unsigned long ln);
int ft_printptr(unsigned long ln);

#endif