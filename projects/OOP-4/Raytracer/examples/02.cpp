void Renderer::writeImage(std::ostream &output)
{
    output << "P3\n" << _width << " " << _height << "\n255\n";
    for (int y = 0; y < _height; y++) {
        for (int x = 0; x < _width; x++) {
            Ray ray = _camera.castRay(x, y);
            output << _scene.computeColor(ray) << "\n";
        }
    }
}
