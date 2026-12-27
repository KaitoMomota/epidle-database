void login_user(server_t *server, client_t *client, char *name)
{
    user_t *user = find_user(server, name);

    if (user == NULL) {
        user = create_user(server, name);
        server_event_user_created(user->uuid, user->name);
    }
    client->user = user;
    server_event_user_logged_in(user->uuid);
}
