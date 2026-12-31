
#include <windows.h>
#include <GL/gl.h>

#include "../include/SeaFloor.h"
#include "../include/texture.h"

SeaFloor::SeaFloor()
{
    textureID = 0;
}

void SeaFloor::init()
{
    textureID = LoadTexture("textures/sand.bmp",255);
}

void SeaFloor::draw() const
{
    glEnable(GL_TEXTURE_2D);

    if (textureID != 0 && textureID != (unsigned int)-1)
    {
        glBindTexture(GL_TEXTURE_2D, textureID);
    }

    glColor3f(1.0f, 1.0f, 1.0f);

    // Same floor and texture mapping, split into small tiles so the
    // per-vertex fog of the fixed pipeline looks correct.
    const int TILES = 50;
    const float SIZE = 200.0f / TILES;

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < TILES; ++i)
    {
        for (int j = 0; j < TILES; ++j)
        {
            float x0 = -100.0f + i * SIZE, x1 = x0 + SIZE;
            float z0 = 100.0f - j * SIZE, z1 = z0 - SIZE;
            float u0 = 5.0f * i / TILES, u1 = 5.0f * (i + 1) / TILES;
            float v0 = 5.0f * j / TILES, v1 = 5.0f * (j + 1) / TILES;

            glTexCoord2f(u0, v0); glVertex3f(x0, 0.0f, z0);
            glTexCoord2f(u1, v0); glVertex3f(x1, 0.0f, z0);
            glTexCoord2f(u1, v1); glVertex3f(x1, 0.0f, z1);
            glTexCoord2f(u0, v1); glVertex3f(x0, 0.0f, z1);
        }
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
}
