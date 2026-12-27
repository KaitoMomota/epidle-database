void print_help(void)
{
    my_putstr("USAGE\n");
    my_putstr("    ./my_rpg [OPTION]\n");
    my_putstr("\n");
    my_putstr("OPTIONS\n");
    my_putstr("    -h    print this help\n");
    my_putstr("    -l    load the last save\n");
    my_putstr("    -d    enable debug mode\n");
    my_putstr("\n");
    my_putstr("CONTROLS\n");
    my_putstr("    Z     move up\n");
    my_putstr("    S     move down\n");
    my_putstr("    Q     move left\n");
    my_putstr("    D     move right\n");
    my_putstr("    E     talk to a character\n");
    my_putstr("    I     open the inventory\n");
    my_putstr("    M     open the map\n");
    my_putstr("    ESC   pause the game\n");
    my_putstr("\n");
    my_putstr("RULES\n");
    my_putstr("    Find the key.\n");
    my_putstr("    Beat the boss.\n");
    my_putstr("    Do not die.\n");
}
