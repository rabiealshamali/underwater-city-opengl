#pragma once

#include "SceneObject.h"

class RocketPlatform : public SceneObject
{
public:
    void init() override;
    void draw() const override;
    void getColliders(std::vector<Collider>& out) const override;

    // Centered at the end of the rocket branch of Roads.cpp.
    float x = 37.0f;
    float y = 0.0f;
    float z = -32.4f;
};
