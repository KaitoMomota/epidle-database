void send_attack(pid_t enemy, int column, int line)
{
    for (int i = 0; i < column; i++) {
        kill(enemy, SIGUSR1);
        usleep(1000);
    }
    for (int i = 0; i < line; i++) {
        kill(enemy, SIGUSR2);
        usleep(1000);
    }
}
