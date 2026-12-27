float get_distance(point_t const *start, point_t end)
{
    float dx = end.x - start->x;
    float dy = end.y - start->y;

    return (sqrtf(dx * dx + dy * dy));
}
