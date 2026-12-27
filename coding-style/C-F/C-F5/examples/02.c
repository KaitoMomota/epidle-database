void draw_box(window_t *window, int x, int y, int width, int height)
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++)
            put_pixel(window, x + j, y + i);
    }
}
