char *replace_alias(shell_t *shell, char *command)
{
    for (alias_t *it = shell->aliases; it != NULL; it = it->next) {
        if (strcmp(it->name, command) == 0)
            return (strdup(it->value));
    }
    return (command);
}
