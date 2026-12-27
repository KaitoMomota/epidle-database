void Core::handleInput(Input input)
{
    if (input == Input::NextGraphical)
        loadGraphical(nextLib(_graphicals));
    else if (input == Input::NextGame)
        loadGame(nextLib(_games));
    else if (input == Input::Menu)
        openMenu();
    else
        _game->handleInput(input);
}
