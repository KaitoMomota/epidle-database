int is_won(map_t *map)
{
    for (int i = 0; i < map->nb_storages; i++) {
        if (map->grid[map->storages[i].y][map->storages[i].x] != 'X')
            return (0);
    }
    endwin();
    return (1);
}
