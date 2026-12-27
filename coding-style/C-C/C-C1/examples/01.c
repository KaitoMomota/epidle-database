direction_t get_direction(char key)
{
    if (key == 'z')
        return (UP);
    else if (key == 's')
        return (DOWN);
    else if (key == 'q')
        return (LEFT);
    else
        return (RIGHT);
}
