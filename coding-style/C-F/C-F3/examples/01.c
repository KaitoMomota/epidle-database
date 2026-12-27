void print_player(player_t const *player)
{
    printf("Name: %s\n", player->name);
    printf("Position: %d, %d\n", player->x, player->y);
    printf("Health: %d / %d, level: %d\n", player->health, player->max_health, player->level);
}
