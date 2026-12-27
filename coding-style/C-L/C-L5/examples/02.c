void print_last_char(char const *str)
{
    size_t length = strlen(str);

    if (length == 0)
        return;
    char last = str[length - 1];
    my_putchar(last);
}
