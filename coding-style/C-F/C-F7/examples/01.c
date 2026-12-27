void apply_damage(player_t *player, weapon_t weapon)
{
    player->health -= weapon.damage;
    if (player->health <= 0) {
        player->health = 0;
        player->alive = false;
    }
}
