char *create_buffer(size_t size)
{
    char *buffer = NULL;

    if ((buffer = malloc(size + 1)) == NULL)
        return (NULL);
    buffer[size] = '\0';
    return (buffer);
}
