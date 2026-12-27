void start_incantation(player_t *player, tile_t *tile)
{
    if (player->level == 1 && tile->linemate >= 1) {
        tile->linemate--;
        dprintf(player->fd, "Elevation underway\n");
        player->level++;
        dprintf(player->fd, "Current level: %d\n", player->level);
    } else
        dprintf(player->fd, "ko\n");
}
