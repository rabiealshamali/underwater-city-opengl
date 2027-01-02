#pragma once

#include "Collision.h"

class SceneObject
{
public:
    virtual void init() {}

    virtual void draw() const = 0;

    virtual void drawTransparent() const {}

    virtual void update(float dt) {}

    // Solid parts of the object, in world space
    virtual void getColliders(std::vector<Collider>& out) const {}

    virtual ~SceneObject() {}

    //hadi ÇĞÇ ÈÏßä ÇŞÊÑÍ ÇÓãÇÚíá ßá ãíä íÍÇæá íÔÊÛá Úáì ÌÒÁ ãÍÏÏ ãÔÇä íÊÚÑİ ãíä ÇÔÊÛá åÇÏ ÇáÔí 

    virtual bool isBlocked(float x, float y, float z) const { return false; }
    
    virtual float distanceToDoor(float x, float z) const { return 100000.0f; }

    virtual void interact(float x, float y, float z) {}
    
    virtual bool ground(float x, float y, float z, float& outY) const { return false; }

};