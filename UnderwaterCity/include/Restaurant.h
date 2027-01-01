#pragma once

#include "SceneObject.h"

class Restaurant : public SceneObject
{
public:
    Restaurant();

    void draw() const override;
    void drawTransparent() const override;

    void update(float dt) override;

    bool tryToggleDoor(
        float cameraX,
        float cameraZ,
        float forwardX,
        float forwardZ
    );
    
    

    bool tryToggleKitchenDoor(
        float cameraX,
        float cameraZ,
        float forwardX,
        float forwardZ
    );
private:
    float doorAngle;
    float doorTargetAngle;
    float kitchenDoorAngle;
    float kitchenDoorTargetAngle;

    void drawBuilding() const;
    void drawRoof() const;
    void drawFrontFacade() const;
    void drawDoor() const;
    void drawFurniture() const;
    void drawNails() const;
};