#pragma once

#pragma once

class Camera
{
public:
    Camera();
 
    void update(const bool* keys, float dt);
    void processMouseMove(float deltaX, float deltaY);
    void apply() const;

    void getPosition(float& px, float& py, float& pz) const { px = x; py = y; pz = z; }
    void setPosition(float px, float py, float pz) { x = px; y = py; z = pz; }

private:
    float x, y, z;     // position
    float yaw, pitch;  // viewing angles (radians)
};
