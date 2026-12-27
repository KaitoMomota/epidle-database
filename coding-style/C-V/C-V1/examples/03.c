void add_score(player_t *player, int points)
{
    int const old_score = player->score;
    int NewScore = old_score + points;

    player->score = NewScore;
}
