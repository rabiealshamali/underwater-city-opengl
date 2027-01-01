#pragma once

#include "Collision.h"

class Camera
{
public:
    Camera();
     float getX() const;
     float getZ() const;

     float getForwardX() const;
     float getForwardZ() const;
    void update(const bool* keys, float dt);
    void processMouseMove(float deltaX, float deltaY);
    void apply() const;

    void getPosition(float& px, float& py, float& pz) const { px = x; py = y; pz = z; }
    void setPosition(float px, float py, float pz) { x = px; y = py; z = pz; }
    Vec3 position() const;
    void setPosition(const Vec3& p);

private:
    float x, y, z;
    float yaw, pitch;
};
