void Game::shoot(Entity ship)
{
    Position &position = _registry.get<Position>(ship);
    Entity missile = _registry.create();

    _registry.add(missile, Position{position.x + 32, position.y});
    _registry.add(missile, Velocity{12, 0});
    _registry.add(missile, Damage{1});
    _server.broadcast(Packet::NewMissile, missile);
}
