#include <ft_printf.h>

int printformatting(char c,va_list ptr)
{
    if (c == 'c')
    {

        return (ft_putchar((char)va_arg(ptr,int)));
    }
    else if (c == 'd' || c == 'i')
    {
        return (ft_putnbr(va_arg(ptr,int)));
    }
    else if (c == 's')
        return (ft_putstr(va_arg(ptr,char *)));
    else if (c == 'p')
        return (ft_printptr((unsigned long)va_arg(ptr,void *)));
    else if (c == 'u')
        return (ft_unsputnbr(va_arg(ptr,unsigned int)));
    else if (c == 'X')
        return (ft_putnbrhexaupper(va_arg(ptr,unsigned int)));
    else if (c == 'x')
        return (ft_putnbrhexalower(va_arg(ptr,unsigned int)));
    else if (c == '%')
        return (ft_putchar('%'));
    return (0);
}
int ft_printf(const char   *format,...)
{
    int count;
    va_list arg_ptr;

    if (!format)
        return (-1);
    va_start(arg_ptr,format);
    count = 0;
    while (*format)
    {
        if  (*format == '%')
        {
            count = count + printformatting(*(++format),arg_ptr);
        }
        else
        {
            ft_putchar(*format);
            count++;
        }
        if (*format)
            format++;     
    }
    va_end(arg_ptr);
    return (count);
}