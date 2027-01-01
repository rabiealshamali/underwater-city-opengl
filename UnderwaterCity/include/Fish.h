#pragma once

#include "SceneObject.h"
#include "Model_3DS.h"

class Fish : public SceneObject
{
private:
    Model_3DS model;

public:
    void init() override;
    void draw() const override;
};
