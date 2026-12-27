void print_permissions(struct stat *file)
{
    my_putchar(S_ISDIR(file->st_mode) ? 'd' : '-');
    my_putchar(file->st_mode & S_IRUSR ? 'r' : '-');
    my_putchar(file->st_mode & S_IWUSR ? 'w' : '-');
    my_putchar(file->st_mode & S_IXUSR ? 'x' : '-');
    my_putchar(file->st_mode & S_IRGRP ? 'r' : '-');
    my_putchar(file->st_mode & S_IWGRP ? 'w' : '-');
    my_putchar(file->st_mode & S_IXGRP ? 'x' : '-');
}
