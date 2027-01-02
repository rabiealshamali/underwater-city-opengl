#ifndef HARBOR_H
#define HARBOR_H

#include <windows.h>
#include <gl.h>
#include "SceneObject.h"

class Harbor : public SceneObject
{
public:
    Harbor();

    void init();
    void update(float dt);
    void draw() const;

private:
    float harborTime;
    unsigned int woodTexture;

    float waveY(float x, float z) const;

    void drawBox(float cx, float cy, float cz,
        float sx, float sy, float sz) const;

    void drawEllipsoid(float cx, float cy, float cz,
        float rx, float ry, float rz) const;
    void drawSeaSeaFloor() const;
    void drawDock(bool shadow = false) const;
    void drawShadows() const;
    void drawHull() const;
    void drawBoat() const;

    void drawWindow(float x, float z, float alpha) const;
    void drawSubmarine() const;

    void drawBuoy(float x, float z, float phase,
        float r, float g, float b) const;

    void drawWater() const;
};

#endif