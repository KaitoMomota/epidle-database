int assemble_champion(char *path)
{
    FILE *source = fopen(path, "r");
    FILE *binary = NULL;

    if (source == NULL)
        return (84);
    binary = fopen(replace_extension(path, ".cor"), "wb");
    write_magic_number(binary, COREWAR_EXEC_MAGIC);
    write_name_and_comment(binary, source);
    while (assemble_line(binary, source) == 0);
    fclose(source);
    fclose(binary);
    return (0);
}
