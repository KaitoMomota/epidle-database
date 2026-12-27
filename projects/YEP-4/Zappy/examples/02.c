void feed_player(player_t *player)
{
    if (player->time_left > 0)
        return;
    if (player->inventory[FOOD] == 0) {
        dprintf(player->fd, "dead\n");
        player->alive = false;
        return;
    }
    player->inventory[FOOD]--;
    player->time_left = 126;
}
