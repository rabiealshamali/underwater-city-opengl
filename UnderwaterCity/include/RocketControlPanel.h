#pragma once

#include "SceneObject.h"
#include "LaunchPhase.h"

class RocketControlPanel : public SceneObject
{
public:
    void init() override;
    void update(float dt) override;
    void draw() const override;
    void drawShadow() const;    // on the seabed
    void getColliders(std::vector<Collider>& out) const override;

    void startCountdown();
    void reset();
    void setRocketPhase(LaunchPhase phase);
    void setFlying();
    bool isCountdownFinished() const { return countdown == 0; }
    bool hitTestLaunchButton(int mouseX, int mouseY) const;

    // Beside the platform on its +X side. Facing -X toward the rocket.
    float x = 47.8f;
    float y = 0.0f;
    float z = -32.4f;
    float rotationY = -90.0f;

private:
    int countdown = 10;
    float timer = 0.0f;

    bool countingDown = false;
    bool flying = false;

    LaunchPhase rocketPhase = PHASE_READY;
    float blinkTime = 0.0f;
    int statusTextures[5] = { 0, 0, 0, 0, 0 };   // one per LaunchPhase

    LaunchPhase status() const;
};