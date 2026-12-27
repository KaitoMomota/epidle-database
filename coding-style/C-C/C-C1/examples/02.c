void open_door(player_t *player, door_t *door)
{
    if (player->alive) {
        if (door->locked) {
            if (player->nb_keys > 0) {
                door->locked = false;
                player->nb_keys--;
            }
        }
    }
}
