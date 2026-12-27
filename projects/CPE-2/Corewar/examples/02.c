void exec_zjmp(vm_t *vm, process_t *process)
{
    int index = read_index(vm->arena, process->pc + 1);

    if (process->carry == 1)
        process->pc = (process->pc + index % IDX_MOD) % MEM_SIZE;
    else
        process->pc = (process->pc + 3) % MEM_SIZE;
}
