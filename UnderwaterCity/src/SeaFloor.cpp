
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
    textureID = LoadTexture("textures/sand.bmp",255);
}

void SeaFloor::draw() const
{
    const float cx = 6.0f, cz = 7.0f, R = 6.0f;   // ‰›” „Êﬁ⁄ «·»Ì  «·’Œ—Ì
    glEnable(GL_TEXTURE_2D);
    if (textureID != 0 && textureID != (unsigned int)-1)
        glBindTexture(GL_TEXTURE_2D, textureID);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 72; i++)
    {
        float a = i * 3.14159265f / 36.0f, s = sinf(a), c = cosf(a);
        float x = cx + R * s, z = cz + R * c;                     // Õ«›… «·Õ›—…
        float tx = s > 0 ? (100 - cx) / s : (-100 - cx) / s;
        float tz = c > 0 ? (100 - cz) / c : (-100 - cz) / c;
        float t = fminf(fabsf(tx), fabsf(tz));
        float X = cx + t * s, Z = cz + t * c;                     // Õ«›… «·»Õ—

        glTexCoord2f((x + 100) / 40, (100 - z) / 40); glVertex3f(x, 0, z);
        glTexCoord2f((X + 100) / 40, (100 - Z) / 40); glVertex3f(X, 0, Z);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}