#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include "../include/camera.h"

Camera::Camera()
    : x(0.0f), y(5.0f), z(20.0f), yaw(0.0f), pitch(-0.25f)
{
}

void Camera::update(const bool* keys, float dt)
{
    float move = 8.0f * dt;
	float turn = 1.5f * dt;
    float fx = sinf(yaw);
    float fz = -cosf(yaw);

    if (keys[VK_LEFT])  yaw -= turn;
    if (keys[VK_RIGHT]) yaw += turn;

    if (keys[VK_UP]) {
        pitch += turn;
        if (pitch > 1.5f) pitch = 1.5f;
    }
    if (keys[VK_DOWN]) {
        pitch -= turn;
        if (pitch < -1.5f) pitch = -1.5f;
    }





    if (keys['W'])
    {
        x += fx * move;
        z += fz * move;
    }

    if (keys['S'])
    {
        x -= fx * move;
        z -= fz * move;
    }

    if (keys['D'])
    {
        x -= fz * move;
        z += fx * move;
    }

    if (keys['A'])
    {
        x += fz * move;
        z -= fx * move;
    }

    if (keys['E'])
        y += move;

    if (keys['Q'])
        y -= move;

    if (y < 0.5f)
        y = 0.5f;
}

void Camera::processMouseMove(float deltaX, float deltaY)
{
    const float sensitivity = 0.0036f;

    yaw += deltaX * sensitivity;
    pitch -= deltaY * sensitivity;

    if (pitch > 1.4f)
        pitch = 1.4f;

    if (pitch < -1.4f)
        pitch = -1.4f;
}

void Camera::apply() const
{
    float dx = sinf(yaw) * cosf(pitch);
    float dy = sinf(pitch);
    float dz = -cosf(yaw) * cosf(pitch);

    gluLookAt(
        x,
        y,
        z,
        x + dx,
        y + dy,
        z + dz,
        0,
        1,
        0
    );
}
float Camera::getX() const
{
    return x;
}

float Camera::getZ() const
{
    return z;
}

float Camera::getForwardX() const
{
    return sinf(yaw);
}

float Camera::getForwardZ() const
{
    return -cosf(yaw);
}

Vec3 Camera::position() const
{
    Vec3 p = { x, y, z };
    return p;
}

void Camera::setPosition(const Vec3& p)
{
    x = p.x;
    y = p.y;
    z = p.z;
}
