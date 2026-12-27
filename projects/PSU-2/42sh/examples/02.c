char *expand_history(history_t *history, char *line)
{
    if (strcmp(line, "!!") == 0)
        return (history->last->command);
    if (line[0] == '!')
        return (find_event(history, line + 1));
    return (line);
}
