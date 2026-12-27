void swap(int *a, int *b)
{
    int tmp = *a;

    /* a takes the value of b */
    *a = *b;
    *b = tmp;
}
