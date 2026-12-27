void swap_values(int *a, int *b)
{
    int* tmp = a;
    int value = *tmp;

    *a = *b;
    *b = value;
}
