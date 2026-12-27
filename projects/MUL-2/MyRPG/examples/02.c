void win_fight(player_t *player, enemy_t *enemy)
{
    player->xp += enemy->xp;
    if (enemy->loot != NULL)
        add_to_inventory(&player->inventory, enemy->loot);
    if (player->xp >= player->next_level) {
        player->level++;
        player->attack += 2;
        player->xp = 0;
    }
    update_quests(player->quests, enemy->type);
}
