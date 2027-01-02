#pragma once

#include <vector>

struct Vec3 { float x, y, z; };
struct Point2 { float a, b; };

// Every solid part is described by a 2D polygon used in one of two ways:
//   LATHE: points are (radius, height), revolved around the vertical axis
//   PRISM: points are (u, height), extruded from -halfWidth to +halfWidth
struct Collider
{
    enum Shape { LATHE, PRISM };

    Shape shape;
    Vec3 pos;           // world position of the local origin
    float yaw;          // degrees around Y, same meaning as glRotatef
    float tilt;         // degrees, same value as Rocket::tilt
    float pivotY;       // height of the point the tilt turns around
    float pivotZ;       // Z offset of the pivot point (for hinges like RockHouse)
    float halfWidth;    // PRISM only
    std::vector<Point2> profile;
};

Collider MakeLathe(Vec3 pos, const Point2* points, int count);
Collider MakePrism(Vec3 pos, float yaw, const Point2* points, int count,
                   float halfWidth);
Collider MakeBox(Vec3 center, float yaw, float width, float height, float depth);

// Keeps a sphere (the camera) outside all colliders and above the sea floor
class CollisionWorld
{
public:
    // from: camera position before input. to: position the input asks for.
    // colliders: this frame's colliders, taken after scene.update().
    Vec3 resolve(Vec3 from, Vec3 to, const std::vector<Collider>& colliders);

private:
    std::vector<Collider> previous;    // last frame, to follow moving objects
};
