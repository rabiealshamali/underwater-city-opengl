#pragma once

class SceneObject
{
public:
    virtual ~SceneObject() {}
    virtual void draw() const = 0;          // solid parts
    virtual void drawTransparent() const {} // glass and water
    virtual void update(float dt) {}        // animation
};
