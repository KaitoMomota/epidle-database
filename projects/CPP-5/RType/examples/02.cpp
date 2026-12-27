void Game::spawnBydos(Wave const &wave)
{
    for (int i = 0; i < wave.size; i++) {
        Entity bydos = _registry.create();

        _registry.add(bydos, Position{SCREEN_WIDTH, i * 64});
        _registry.add(bydos, Velocity{-wave.speed, 0});
        _registry.add(bydos, Health{wave.health});
    }
}
