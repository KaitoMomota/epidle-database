bool is_server_full(server_t const *server)
{
    return (server->nb_clients >= 128);
}
