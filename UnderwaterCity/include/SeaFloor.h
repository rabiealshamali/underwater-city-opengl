
#pragma once

#include "SceneObject.h"

class SeaFloor : public SceneObject
{
private:
    unsigned int textureID;

public:
    SeaFloor();

    void init() override;
    void draw() const override;
};
