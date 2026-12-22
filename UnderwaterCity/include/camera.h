#pragma once

class Camera
{
public:
    Camera();
    void update(const bool* keys, float dt);  // move using the keyboard
    void apply() const;                       // calls gluLookAt

private:
    float x, y, z;     // position
    float yaw, pitch;  // viewing angles (radians)
};
