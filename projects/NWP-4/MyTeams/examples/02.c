void create_channel(client_t *client, char *name, char *description)
{
    channel_t *channel = NULL;

    if (client->team == NULL)
        return;
    channel = new_channel(name, description);
    add_channel(client->team, channel);
    server_event_channel_created(client->team->uuid,
        channel->uuid, name);
}
