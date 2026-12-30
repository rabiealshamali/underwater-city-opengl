#pragma once

#include "SceneObject.h"

class RocketControlPanel : public SceneObject
{
public:
    void init() override;
    void update(float dt) override;
    void draw() const override;

    void startCountdown();
    void setFlying();
    bool isCountdownFinished() const { return countdown == 0; }

    // Position and facing. At rotationY = 90 the screens face +X.
    float x = 6.5f;
    float y = 0.0f;
    float z = 0.0f;
    float rotationY = 90.0f;

private:
    int countdown = 10;
    float timer = 0.0f;

    bool countingDown = false;
    bool flying = false;

    int screen2 = 0;
};