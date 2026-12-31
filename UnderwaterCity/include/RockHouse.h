#pragma once
#include "SceneObject.h"
#include "Model_3DS.h"
#include "Furniture.h"

class RockHouse : public SceneObject
{
public:
    RockHouse(float x, float z);
    void init() override;
    void update(float dt) override;
    void draw() const override;
    bool isBlocked(float x, float y, float z) const override;
    bool ground(float x, float y, float z, float& outY) const override;
    float distanceToDoor(float x, float z) const override;
    void interact(float x, float y, float z) override;
    void tvPower() { tvOn = !tvOn; }
    void tvChannel(float x, float z)
    {
        float dx = x - (px + 0.6f), dz = z - (pz - 0.1f);   // „ﬂ«‰ «·ÿ«Ê·…
        if (!tvOn || dx * dx + dz * dz > 1.8f * 1.8f) return;
        channel = (channel + 1) % 3;
    }

private:
    void halfSphere(bool top) const;
    float px, pz, angle;
    bool open;
    mutable GLTexture rock, wood;
    mutable Model_3DS tv, bed;
    Table table;
    Chair chair;
    bool tvOn = true;
    int channel = 0;
    mutable GLTexture screens[4];     // 3 ﬁ‰Ê«  + «·”Êœ«¡
};
