#pragma once

#include "SceneObject.h"
#include "Model_3DS.h"
#include "LaunchPhase.h"

class Rocket : public SceneObject
{
public:
    void init() override;
    void update(float dt) override;
    void draw() const override;
    void drawShadow(float planeY) const;
    // Draws on the deck only while the whole shadow fits on it
    void drawDeckShadow(float deckY, float centerX, float centerZ, float radius) const;
    void getColliders(std::vector<Collider>& out) const override;

    void launch();    // starts ignition; ignored if already launched
    void reset();     // puts the rocket back on the pad
    LaunchPhase phase() const;

    // Same X/Z as the platform; bottom rests on the launch pad.
    float x = 37.0f;
    float y = 0.67f;
    float z = -32.4f;

private:
    // Model_3DS::Draw() is not const, so the models are mutable
    mutable Model_3DS body;
    mutable Model_3DS glass;

    bool launched = false;
    float time = 0.0f;       // seconds since ignition
    float height = 0.0f;     // distance climbed above the pad
    float sway = 0.0f;       // sine-wave offset on X
    float tilt = 0.0f;       // lean angle in degrees (+ means to the right, +X)

    void drawFlame() const;
    void applyTransforms() const;
};