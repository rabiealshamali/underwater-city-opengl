
#pragma once

#include "SceneObject.h"
#include "Model_3DS.h"
#include "RoomLight.h"

class SpongeBobHouse : public SceneObject
{
private:

    RoomLight light;

    // ==============================
    // House Models
    // ==============================

    Model_3DS houseBody;
    Model_3DS roofCrown;

    Model_3DS frontDoor;

    Model_3DS windowFrame;
    Model_3DS windowGlass;

    Model_3DS bed, sofa, table, lamp;


    // ==============================
    // Door State
    // ==============================

    float doorAngle;

    float targetDoorAngle;

    float doorRotationSpeed;

    bool isDoorOpen;

    bool isPlayerNear;


    // ==============================
    // Door Pivot
    // يجب ضبطه حسب نقطة المفصلة في الموديل
    // ==============================

    float doorPivotX;
    float doorPivotY;
    float doorPivotZ;


    // ==============================
    // House Transform
    // ==============================

    float houseX;
    float houseY;
    float houseZ;

    float houseScale;


public:

    SpongeBobHouse(float x, float z);

    void init() override;

    void update(float dt) override;

    void draw() const override;

    void drawTransparent() const override;


    // ==============================
    // Door Controls
    // ==============================

    void setPlayerNear(bool isNear);

    void toggleDoor();

    bool getDoorState() const;


    void getColliders(std::vector<Collider>& out) const override;

    float distanceToDoor(float x, float z) const override;

    void interact(float x, float y, float z) override;

	void shadow() const;
};
