#pragma once
#include <vector>
#include "SceneObject.h"

class Scene
{
public:
    ~Scene();

    void add(SceneObject* object);

    void init();

    void update(float dt);

    void draw() const;

    // hadi
    void resolve(float ox, float oy, float oz, float& x, float& y, float& z) const;

    void interact(float x, float y, float z);

    bool isBlocked(float x, float y, float z) const;

    bool ground(float x, float y, float z, float& outY) const;
    //
    void getColliders(std::vector<Collider>& out) const;

private:
    std::vector<SceneObject*> objects;
};