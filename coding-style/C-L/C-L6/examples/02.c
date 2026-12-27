int count_enemies(enemy_t const *enemies)
{
    int count = 0;

    for (enemy_t const *it = enemies; it != NULL; it = it->next)
        count++;

    return (count);
}
