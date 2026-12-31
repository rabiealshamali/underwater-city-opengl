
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

    glBegin(GL_QUADS);

    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(-100.0f, 0.0f, 100.0f);

    glTexCoord2f(5.0f, 0.0f);
    glVertex3f(100.0f, 0.0f, 100.0f);

    glTexCoord2f(5.0f, 5.0f);
    glVertex3f(100.0f, 0.0f, -100.0f);

    glTexCoord2f(0.0f, 5.0f);
    glVertex3f(-100.0f, 0.0f, -100.0f);

    glEnd();

    glDisable(GL_TEXTURE_2D);
}
