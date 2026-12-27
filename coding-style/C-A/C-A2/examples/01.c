char *duplicate_string(char const *src)
{
    int size = strlen(src) + 1;
    char *copy = malloc(sizeof(char) * size);

    if (copy == NULL)
        return (NULL);
    strcpy(copy, src);
    return (copy);
}
