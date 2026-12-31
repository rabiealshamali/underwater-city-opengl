#pragma once
#pragma once

#include "SceneObject.h"
#include <vector>

class Bubbles : public SceneObject
{
public:
    Bubbles();

    // Add a bubble source at any world position.
    void addSource(
        float x,
        float y,
        float z,
        int count = 8,
        float maxHeight = 9.0f,
        float speed = 1.2f
    );

    void update(float dt) override;

    // Bubbles are transparent objects.
    void draw() const override {}
    void drawTransparent() const override;

private:
    struct Source
    {
        float x, y, z;
        int count;
        float maxHeight;
        float speed;
    };

    std::vector<Source> sources;
    float time;
};