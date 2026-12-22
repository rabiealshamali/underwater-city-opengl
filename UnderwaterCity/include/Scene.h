#pragma once
#include <vector>
#include "SceneObject.h"

class Scene
{
public:
    ~Scene();
    void add(SceneObject* object);
    void update(float dt);
    void draw() const;

private:
    std::vector<SceneObject*> objects;
};