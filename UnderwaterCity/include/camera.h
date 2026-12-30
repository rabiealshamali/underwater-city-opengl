#pragma once

class Camera
{
public:
    Camera();

    void update(const bool* keys, float dt);
    void processMouseMove(float deltaX, float deltaY);
    void apply() const;

private:
    float x, y, z;
    float yaw, pitch;
};
