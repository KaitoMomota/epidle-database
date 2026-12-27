void mark_island(char **world, int y, int x, char id)
{
    if (y < 0 || x < 0 || world[y] == NULL)
        return;
    if (world[y][x] != 'X')
        return;
    world[y][x] = id;
    mark_island(world, y - 1, x, id);
    mark_island(world, y + 1, x, id);
    mark_island(world, y, x - 1, id);
    mark_island(world, y, x + 1, id);
}
