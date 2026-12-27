int sort_parts(part_t **parts, char *flag)
{
    if (my_strcmp(flag, "TYPE") == 0)
        return (sort_list(parts, &compare_type));
    if (my_strcmp(flag, "NAME") == 0)
        return (sort_list(parts, &compare_name));
    if (my_strcmp(flag, "ID") == 0)
        return (sort_list(parts, &compare_id));
    return (84);
}
