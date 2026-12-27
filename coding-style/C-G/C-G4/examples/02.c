static const int MAX_SCORE = 999;
static int best_score = 0;

void save_score(int score)
{
    if (score > best_score && score <= MAX_SCORE)
        best_score = score;
}
