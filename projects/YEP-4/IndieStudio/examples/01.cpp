void Bomb::explode(Map &map)
{
    for (auto const &direction : DIRECTIONS) {
        for (int i = 1; i <= _range; i++) {
            Vector2 target = _position + direction * i;

            if (map.isWall(target))
                break;
            map.addFlame(target);
            if (map.destroyCrate(target))
                break;
        }
    }
    _owner.giveBombBack();
}
