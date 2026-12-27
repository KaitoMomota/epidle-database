void handle_click(game_t *game, sfMouseButtonEvent click)
{
    sfFloatRect hitbox = sfSprite_getGlobalBounds(game->duck);

    if (sfFloatRect_contains(&hitbox, click.x, click.y)) {
        sfSound_play(game->gunshot);
        game->score++;
        reset_duck(game);
    } else
        game->lives--;
}
