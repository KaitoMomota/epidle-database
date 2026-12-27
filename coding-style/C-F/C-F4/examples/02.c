void init_player(player_t *player)
{
    player->x = 0;
    player->y = 0;
    player->speed = 1;
    player->level = 1;
    player->health = MAX_HEALTH;
    player->max_health = MAX_HEALTH;
    player->mana = MAX_MANA;
    player->max_mana = MAX_MANA;
    player->attack = 1;
    player->defense = 1;
    player->nb_keys = 0;
    player->nb_coins = 0;
    player->nb_potions = 0;
    player->experience = 0;
    player->alive = true;
    player->weapon = NULL;
    player->armor = NULL;
    player->quest = NULL;
    player->pet = NULL;
    player->direction = DOWN;
    player->inventory = create_inventory();
}
