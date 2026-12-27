void print_top_branch(unsigned int size)
{
    for (unsigned int i = 0; i < size; i++) {
        print_spaces(size * 3 - i);
        my_putchar('*');
        if (i > 0) {
            print_spaces(i * 2 - 1);
            my_putchar('*');
        }
        my_putchar('\n');
    }
}
