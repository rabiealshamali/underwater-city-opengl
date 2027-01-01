#pragma once

#include "SceneObject.h"

class RocketPlatform : public SceneObject
{
public:
    void init() override;
    void draw() const override;
    void getColliders(std::vector<Collider>& out) const override;

    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};