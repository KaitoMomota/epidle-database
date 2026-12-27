void print_turn(robot_t *robots, int nb_robots)
{
    for (int i = 0; i < nb_robots; i++) {
        if (robots[i].has_moved)
            printf("P%d-%s ", robots[i].id, robots[i].room->name);
    }
    printf("\n");
}
