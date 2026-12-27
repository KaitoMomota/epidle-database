void enter_passive_mode(client_t *client)
{
    int port = open_data_socket(client);

    dprintf(client->fd, "227 Entering Passive Mode (%s,%d,%d).\r\n",
        client->ip, port / 256, port % 256);
    client->mode = PASSIVE;
}
