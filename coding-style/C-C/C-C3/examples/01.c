int load_map(map_t *map, char const *path)
{
    int fd = open(path, O_RDONLY);

    if (fd == -1)
        goto error;
    read_map(map, fd);
    close(fd);
    return (0);
    error:
    my_putstr("Cannot load map\n");
    return (-1);
}
