#include <unistd.h>
#include <stdarg.h>

int ft_putchar(char c)
{
    return write(1, &c, 1);
}
int ft_putstr(char *s)
{
    int len = 0;
    if (!s)
        return (write(1, "(null)", 6));
    while (s[len] != '\0')
        ft_putchar(s[len++]);
    return (len);
}
int ft_putnbr(int n)
{
    int len = 0;
    long nbr = n;

    if (n < 0)
    {
        len += ft_putchar('-');
        nbr = -nbr;
    }
    if (nbr >= 10)
        len += ft_putnbr(nbr / 10);
    len += ft_putchar((nbr % 10) + '0');
    return (len);
}
int ft_puthex(unsigned int n)
{
    int len = 0;
    char *base = "0123456789abcdef";

    if (n >= 16)
        len += ft_puthex(n / 16);
    len += ft_putchar(base[n % 16]);
    return (len);
}

int ft_printf(const char *format, ...)
{
    va_list args;
    int i = 0;
    int count = 0;

    va_start(args, format);
    while (format[i])
    {
        if (format[i] == '%' && format[i + 1])
        {
            i++;
            if (format[i] == 's')
                count += ft_putstr(va_arg(args, char *));
            else if (format[i] == 'd')
                count += ft_putnbr(va_arg(args, int));
            else if (format[i] == 'x')
                count += ft_puthex(va_arg(args, unsigned int));
            else
                count += ft_putchar(format[i]);
        }
        else
            count += ft_putchar(format[i]);
        i++;
    }
    va_end(args);
    return count;
}
