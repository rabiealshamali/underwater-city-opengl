#pragma once

class Camera
{
public:
    Camera();
    void update(const bool* keys, float dt);  // move using the keyboard
    void apply() const;                       // calls gluLookAt

    void getPosition(float& px, float& py, float& pz) const { px = x; py = y; pz = z; }
    void setPosition(float px, float py, float pz) { x = px; y = py; z = pz; }

private:
    float x, y, z;     // position
    float yaw, pitch;  // viewing angles (radians)
};
