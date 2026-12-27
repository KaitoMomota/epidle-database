void use_pencil(canvas_t *canvas, sfVector2i mouse)
{
    int size = canvas->tool.size;

    for (int y = -size; y <= size; y++) {
        for (int x = -size; x <= size; x++) {
            if (x * x + y * y <= size * size)
                sfImage_setPixel(canvas->image, mouse.x + x,
                    mouse.y + y, canvas->tool.color);
        }
    }
}
