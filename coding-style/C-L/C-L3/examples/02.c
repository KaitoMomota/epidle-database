int get_max(int const *array, int size)
{
    int max = array[0];

    for (int i = 1; i < size; i++)
        max = (array[i] > max ? array[i] : max);
    return(max);
}
