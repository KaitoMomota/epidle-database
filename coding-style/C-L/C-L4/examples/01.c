void heal_player(player_t *player)
{
    if (player->nb_potions > 0) {
        player->nb_potions--;
        player->health = player->max_health;
    }
    else {
        my_putstr("No potion left\n");
    }
}
