#pragma once
#include "SceneObject.h"
#include "Model_3DS.h"
#include "Furniture.h"
#include "RoomLight.h"
class StoneHouse : public SceneObject
{
public:
    StoneHouse(float x, float z);
    void init() override;
    void update(float dt) override;
    void draw() const override;
    void drawTransparent() const override;
    void shadow() const;
    void getColliders(std::vector<Collider>& out) const override;
    bool ground(float x, float y, float z, float& outY) const override;
    float distanceToDoor(float x, float z) const override;
    void interact(float x, float y, float z) override;

private:
    Table codeTable;
    Chair codeChair;
    mutable GLTexture woodTex;
    RoomLight light;
    float px, pz, doorAngle;
    bool open;
    mutable Model_3DS house, door, bed, sofa, table, lamp;
};
