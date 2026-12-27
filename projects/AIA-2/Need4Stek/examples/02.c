int check_end(char *answer)
{
    if (strstr(answer, "Track Cleared") == NULL)
        return (0);
    printf("CAR_FORWARD:0.0\n");
    printf("STOP_SIMULATION\n");
    return (1);
}
