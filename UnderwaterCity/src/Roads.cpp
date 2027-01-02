#include <windows.h>
#include <GL/gl.h>
#include "Roads.h"
#include "texture.h"

namespace
{
    const float ROAD_Y = 0.05f;
    const float X_START = -100.0f; // main road: 200 units along X
    const float X_END = 100.0f;
    const float ROAD_Z = -2.0f;   // same line as the old main street
    const float HALF_WIDTH = 6.0f;    // total width 12, borders included
    const float BORDER = 1.0f;
    const float TILE = 10.0f;   // one texture repeat = 10 x 10 units
    const float STRIPE = 4.0f;    // length of one border colour block

    // endZ > ROAD_Z: branch toward +Z (top of the sketch), else toward -Z.
    struct Branch { float x, width, endZ; };

    // Keep each side in increasing X order.
    const Branch BRANCHES[] = {
        { -17.0f, 11.0f,  12.0f },  // restaurant (future)
        {   0.0f, 11.0f,  82.0f }, // harbor dock entrance
        {   6.0f,  5.0f,   9.5f },  // RockHouse entrance
        {  25.0f,  5.0f,   9.5f },  // StoneHouse entrance
        {  40.0f,  5.0f,   9.5f },  // SpongeBobHouse entrance
        { -17.0f, 11.0f,  -9.0f },  // playground + coral garden
        {  37.0f,  6.0f, -24.0f },  // rocket platform
    };
    const int BRANCH_COUNT = sizeof(BRANCHES) / sizeof(BRANCHES[0]);

    // Flat rectangle facing +Y. Requires x0 < x1 and z0 < z1.
    void quad(float x0, float z0, float x1, float z1)
    {
        glTexCoord2f(x0 / TILE, z0 / TILE); glVertex3f(x0, ROAD_Y, z0);
        glTexCoord2f(x0 / TILE, z1 / TILE); glVertex3f(x0, ROAD_Y, z1);
        glTexCoord2f(x1 / TILE, z1 / TILE); glVertex3f(x1, ROAD_Y, z1);
        glTexCoord2f(x1 / TILE, z0 / TILE); glVertex3f(x1, ROAD_Y, z0);
    }

    // Alternating coral / sand blocks along X or along Z.
    void borderStrip(float x0, float z0, float x1, float z1, bool alongX)
    {
        float from = alongX ? x0 : z0;
        float to = alongX ? x1 : z1;
        int i = 0;
        for (float a = from; a < to; a += STRIPE, ++i)
        {
            float b = (a + STRIPE < to) ? a + STRIPE : to;
            if (i % 2 == 0) glColor3f(0.94f, 0.48f, 0.39f);
            else            glColor3f(1.00f, 0.83f, 0.48f);
            if (alongX) quad(a, z0, b, z1);
            else        quad(x0, a, x1, b);
        }
    }

    // Long border of the main road, left open where branches join.
    void mainBorder(bool plusSide)
    {
        float z0 = plusSide ? ROAD_Z + HALF_WIDTH - BORDER : ROAD_Z - HALF_WIDTH;
        float z1 = z0 + BORDER;
        float x = X_START;
        for (int i = 0; i < BRANCH_COUNT; ++i)
        {
            const Branch& br = BRANCHES[i];
            if ((br.endZ > ROAD_Z) != plusSide) continue;
            float inner = br.width * 0.5f - BORDER;
            borderStrip(x, z0, br.x - inner, z1, true);
            x = br.x + inner;
        }
        borderStrip(x, z0, X_END, z1, true);
    }
}

void Roads::init()
{
    roadTexture = LoadTexture("textures/road_bikini.bmp", 255);
}

void Roads::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POLYGON_BIT |
        GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-3.0f, -3.0f);

    if (roadTexture != 0 && roadTexture != (unsigned int)-1)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, roadTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    else
    {
        glColor3f(0.42f, 0.81f, 0.80f); // plain turquoise if loading fails
    }

    const float inner = HALF_WIDTH - BORDER;

    // Surfaces do not overlap each other.
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    quad(X_START + BORDER, ROAD_Z - inner, X_END - BORDER, ROAD_Z + inner);
    for (int i = 0; i < BRANCH_COUNT; ++i)
    {
        const Branch& br = BRANCHES[i];
        float h = br.width * 0.5f - BORDER;
        if (br.endZ > ROAD_Z) quad(br.x - h, ROAD_Z + inner, br.x + h, br.endZ);
        else                  quad(br.x - h, br.endZ, br.x + h, ROAD_Z - inner);
    }
    glEnd();

    // Borders
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    mainBorder(true);
    mainBorder(false);
    borderStrip(X_START, ROAD_Z - inner, X_START + BORDER, ROAD_Z + inner, false);
    borderStrip(X_END - BORDER, ROAD_Z - inner, X_END, ROAD_Z + inner, false);
    for (int i = 0; i < BRANCH_COUNT; ++i)
    {
        const Branch& br = BRANCHES[i];
        float h = br.width * 0.5f;
        bool plus = br.endZ > ROAD_Z;
        float z0 = plus ? ROAD_Z + HALF_WIDTH : br.endZ;
        float z1 = plus ? br.endZ : ROAD_Z - HALF_WIDTH;
        borderStrip(br.x - h, z0, br.x - h + BORDER, z1, false);
        borderStrip(br.x + h - BORDER, z0, br.x + h, z1, false);
    }
    glEnd();

    glPopAttrib();
}