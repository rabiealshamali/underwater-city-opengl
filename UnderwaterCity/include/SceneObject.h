#pragma once

class SceneObject
{
public:
    virtual void init() {}

    virtual void draw() const = 0;

    virtual void drawTransparent() const {}

    virtual void update(float dt) {}

    virtual ~SceneObject() {}
};