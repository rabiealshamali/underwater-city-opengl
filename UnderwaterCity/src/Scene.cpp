#include <windows.h>
#include <GL/gl.h>
#include "../include/Scene.h"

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

// hadi


bool Scene::isBlocked(float x, float y, float z) const
{
    for (SceneObject* o : objects)
        if (o->isBlocked(x, y, z)) return true;
    return false;
}

void Scene::resolve(float ox, float oy, float oz, float& x, float& y, float& z) const
{
    float nx = x, ny = y, nz = z;
    x = ox; y = oy; z = oz;
    if (!isBlocked(nx, y, z)) x = nx;   // �� ���� ���� ������ ��� ������
    if (!isBlocked(x, y, nz)) z = nz;
    if (!isBlocked(x, ny, z)) y = ny;
}

void Scene::interact(float x, float y, float z)
{
    SceneObject* nearest = nullptr;
    float best = 2.5f;                  // ����� �������
    for (SceneObject* o : objects)
    {
        float d = o->distanceToDoor(x, z);
        if (d < best) { best = d; nearest = o; }
    }
    if (nearest) nearest->interact(x, y, z);
}

bool Scene::ground(float x, float y, float z, float& outY) const
{
    for (SceneObject* o : objects)
        if (o->ground(x, y, z, outY)) return true;
    return false;
}

//
void Scene::getColliders(std::vector<Collider>& out) const
{
    for (SceneObject* o : objects) o->getColliders(out);
}
