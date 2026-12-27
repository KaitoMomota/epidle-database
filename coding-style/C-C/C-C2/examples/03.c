void update_player(player_t *player)
{
    move_player(player);
    player->health > 0 ? draw_player(player) : kill_player(player);
}
