#pragma once
#include "SceneObject.h"
#include "Model_3DS.h"
#include "Furniture.h"
#include "RoomLight.h"

class RockHouse : public SceneObject
{
public:
    RockHouse(float x, float z);
    void init() override;
    void update(float dt) override;
    void draw() const override;
    void shadow() const;
    void getColliders(std::vector<Collider>& out) const override;
    bool ground(float x, float y, float z, float& outY) const override;
    float distanceToDoor(float x, float z) const override;
    void interact(float x, float y, float z) override;
    void tvPower(float x, float z)
    {
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
        float dx = x - px, dz = z - pz;
        if (dx * dx + dz * dz < 6.0f * 6.0f) tvOn = !tvOn;   // ÏÇÎá ÇáÈíÊ ÝÞØ
    }
    void tvChannel(float x, float z)
    {
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
        float dx = x - (px + 0.6f), dz = z - (pz - 0.1f);   // ÏÇÎá ÇáÈíÊ ÝÞØd
        if (dx * dx + dz * dz < 6.0f * 6.0f)
            channel = (channel + 1) % 3;
        return;
    }

private:
    RoomLight light;
    void halfSphere(bool top) const;
    float px, pz, angle;
    bool open;
    mutable GLTexture rock, wood;
    mutable Model_3DS tv, bed;
    Table table;
    Chair chair;
    bool tvOn = true;
    int channel = 0;
    mutable GLTexture screens[4];     // 3 ÞäæÇÊ + ÇáÓæÏÇÁ
};
