void print_array(int const *array, int size)
{
    for (int i = 0; i <size; i++) {
        my_put_nbr(array[i]);
        my_putchar('\n');
    }
}
