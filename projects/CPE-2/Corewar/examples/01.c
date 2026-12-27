void check_lives(vm_t *vm)
{
    for (int i = 0; i < vm->nb_champions; i++) {
        if (!vm->champions[i].said_live)
            vm->champions[i].alive = false;
        vm->champions[i].said_live = false;
    }
    if (vm->nb_live >= NBR_LIVE) {
        vm->cycle_to_die -= CYCLE_DELTA;
        vm->nb_live = 0;
    }
}
