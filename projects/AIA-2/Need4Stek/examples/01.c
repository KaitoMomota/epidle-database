void drive(float *lidar)
{
    float left = lidar[0];
    float front = lidar[15];
    float right = lidar[31];

    if (front > 1500)
        printf("CAR_FORWARD:0.8\n");
    else
        printf("CAR_FORWARD:0.2\n");
    if (left > right)
        printf("WHEELS_DIR:0.3\n");
    else
        printf("WHEELS_DIR:-0.3\n");
}
