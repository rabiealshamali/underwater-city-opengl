#pragma once
#include "SceneObject.h"

// Straight boulevard with T-shaped branches for the underwater town.
class Roads : public SceneObject
{
private:
    unsigned int roadTexture = 0;
public:
    void init() override;
    void draw() const override;
};