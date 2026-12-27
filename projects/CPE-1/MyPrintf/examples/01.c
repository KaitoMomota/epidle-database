void print_unsigned(char flag, va_list *args)
{
    unsigned int nb = va_arg(*args, unsigned int);

    if (flag == 'b')
        put_nbr_base(nb, "01");
    if (flag == 'o')
        put_nbr_base(nb, "01234567");
    if (flag == 'x')
        put_nbr_base(nb, "0123456789abcdef");
    if (flag == 'X')
        put_nbr_base(nb, "0123456789ABCDEF");
}
