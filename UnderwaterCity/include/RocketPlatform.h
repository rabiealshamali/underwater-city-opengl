#pragma once

#include "SceneObject.h"

class Rocket;
class RocketControlPanel;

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

    // The platform is drawn first, so it also draws their shadows
    const Rocket* rocket = nullptr;
    const RocketControlPanel* panel = nullptr;

private:
    // withBase is false for the deck: only columns and beams cast there
    void drawShadow(float planeY, bool withBase) const;
};