void select_tool(canvas_t *canvas, button_t *button)
{
    if (button->id == ERASER)
        canvas->tool.color = sfWhite;
    if (button->id == PENCIL)
        canvas->tool.color = canvas->palette.selected;
    if (button->id == SAVE_FILE)
        sfImage_saveToFile(canvas->image, canvas->path);
}
