#include <windows.h>
#include <GL/gl.h>
#include <cmath>

#include "../include/SeaFloor.h"
#include "../include/texture.h"

SeaFloor::SeaFloor()
{
    textureID = 0;
}

void SeaFloor::init()
{
    textureID = LoadTexture("textures/sand.bmp", 255);
}

void SeaFloor::draw() const
{
    const float cx = 6.0f, cz = 7.0f, R = 6.0f;   // hole of the rock house
    const int SEGMENTS = 72, RINGS = 50;          // small tiles for the fog

    glEnable(GL_TEXTURE_2D);
    if (textureID != 0 && textureID != (unsigned int)-1)
        glBindTexture(GL_TEXTURE_2D, textureID);
    glColor3f(1.0f, 1.0f, 1.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);

    for (int i = 0; i < SEGMENTS; i++)
    {
        glBegin(GL_QUAD_STRIP);
        for (int k = 0; k <= RINGS; k++)
        {
            for (int side = 0; side < 2; side++)
            {
                float a = (i + side) * 6.2831853f / SEGMENTS;
                float s = sinf(a), c = cosf(a);
                float tx = s > 0 ? (100 - cx) / s : (-100 - cx) / s;
                float tz = c > 0 ? (100 - cz) / c : (-100 - cz) / c;
                float far_ = fminf(fabsf(tx), fabsf(tz));
                float t = R + (far_ - R) * k / RINGS;
                float x = cx + t * s, z = cz + t * c;

                glTexCoord2f((x + 100) / 40, (100 - z) / 40);
                glVertex3f(x, 0.0f, z);
            }
        }
        glEnd();
    }

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);

    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(-100.0f, 0.0f, 100.0f);

    glTexCoord2f(200.0f, 0.0f);
    glVertex3f(100.0f, 0.0f, 100.0f);

    glTexCoord2f(200.0f, 200.0f);
    glVertex3f(100.0f, 0.0f, -100.0f);

    glTexCoord2f(0.0f, 200.0f);
    glVertex3f(-100.0f, 0.0f, -100.0f);

    glEnd();

    glDisable(GL_TEXTURE_2D);
}