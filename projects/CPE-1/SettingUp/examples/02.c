void draw_square(char **map, square_t *biggest)
{
    for (int i = 0; i < biggest->size; i++) {
        for (int j = 0; j < biggest->size; j++)
            map[biggest->y + i][biggest->x + j] = 'x';
    }
}
