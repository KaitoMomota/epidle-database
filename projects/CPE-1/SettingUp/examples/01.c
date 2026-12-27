int get_square_size(int **sizes, char **map, int y, int x)
{
    if (map[y][x] == 'o')
        return (0);
    if (y == 0 || x == 0)
        return (1);
    return (1 + min(sizes[y - 1][x],
        min(sizes[y][x - 1], sizes[y - 1][x - 1])));
}
