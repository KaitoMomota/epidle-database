/* Frees every line, then the array itself */
void free_array(char **array)
{
    for (int i = 0; array[i] != NULL; i++)
        free(array[i]);
    free(array); // no leak
}
