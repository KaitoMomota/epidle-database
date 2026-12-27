int test_strlen(void)
{
    void *lib = dlopen("./libasm.so", RTLD_LAZY);
    size_t (*asm_strlen)(char const *);

    if (lib == NULL)
        return (84);
    asm_strlen = dlsym(lib, "strlen");
    if (asm_strlen("Hello") != strlen("Hello"))
        return (1);
    return (0);
}
