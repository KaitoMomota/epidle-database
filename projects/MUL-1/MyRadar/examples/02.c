int is_plane_safe(plane_t *plane, tower_t *towers, int nb)
{
    float dx;
    float dy;

    for (int i = 0; i < nb; i++) {
        dx = plane->x - towers[i].x;
        dy = plane->y - towers[i].y;
        if (sqrt(dx * dx + dy * dy) <= towers[i].radius)
            return (1);
    }
    return (0);
}
