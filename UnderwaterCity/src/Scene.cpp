#include <windows.h>
#include <GL/gl.h>
#include "Scene.h"

Scene::~Scene()
{
    for (SceneObject* o : objects) delete o;
}

void Scene::add(SceneObject* object) { objects.push_back(object); }

void Scene::update(float dt)
{
    for (SceneObject* o : objects) o->update(dt);
}
void Scene::init()
{
    for (SceneObject* o : objects)
    {
        o->init();
    }
}
void Scene::draw() const
{
    // Solid parts first, transparent parts last
    for (SceneObject* o : objects) { glPushMatrix(); o->draw(); glPopMatrix(); }
    for (SceneObject* o : objects) { glPushMatrix(); o->drawTransparent(); glPopMatrix(); }
}