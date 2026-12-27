bool Sphere::hits(Ray const &ray) const
{
    Vector3D distance = ray.origin - _center;
    double a = ray.direction.dot(ray.direction);
    double b = 2 * distance.dot(ray.direction);
    double c = distance.dot(distance) - _radius * _radius;

    return b * b - 4 * a * c >= 0;
}
