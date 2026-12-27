void parse_line(maze_t *maze, char *line)
{
    if (strcmp(line, "##start") == 0)
        maze->next_room = START;
    if (strcmp(line, "##end") == 0)
        maze->next_room = END;
    if (line[0] == '#')
        return;
    if (strchr(line, '-') != NULL)
        add_tunnel(maze, line);
    else
        add_room(maze, line);
}
