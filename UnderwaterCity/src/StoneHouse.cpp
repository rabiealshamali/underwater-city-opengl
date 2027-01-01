#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include "../include/StoneHouse.h"

static const float EYE = 1.4f;        // camera height above the floor
static const float DEG = 57.29578f;

// house size: change these two only (collision, stairs and door follow)
static const float SW = 0.75;         // width
static const float SH = 1.15f;         // height

// angle around the house: 0 = door (+z), 90 = +x, 180 = back
static float angleOf(float x, float z)
{
    float a = atan2f(x, z) * DEG;
    return a < 0 ? a + 360.0f : a;
}

// 12 steps, from angle 100 to 250
static float stepTop(float a) { return ((int)((a - 100.0f) / 12.5f) + 1) * 0.25f; }

StoneHouse::StoneHouse(float x, float z) : px(x), pz(z), doorAngle(0), open(false) {}

void StoneHouse::init()
{
    char a[] = "models/stone_house/stone_house.3ds";
    char b[] = "models/stone_house/stone_door.3ds";
    char c[] = "models/spongebob_house/bed.3ds";
    char d[] = "models/spongebob_house/sofa.3ds";
    char e[] = "models/spongebob_house/table.3ds";
    char f[] = "models/spongebob_house/lamp.3ds";
    house.Load(a); door.Load(b); bed.Load(c); sofa.Load(d); table.Load(e); lamp.Load(f);
    woodTex.LoadBMP("textures/wood.bmp");
}

void StoneHouse::update(float dt)
{
    float target = open ? 100.0f : 0.0f, step = 100.0f * dt;
    if (doorAngle < target) doorAngle = fminf(doorAngle + step, target);
    else                    doorAngle = fmaxf(doorAngle - step, target);
}

static void place(Model_3DS& m, float x, float y, float z, float angle, float s)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(angle, 0, 1, 0);
    glScalef(s, s * SW / SH, s);      // keep furniture proportions
    m.Draw();
    glPopMatrix();
}

void StoneHouse::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(px, 0, pz);
    glScalef(SW, SH, SW);

    glPushMatrix(); house.Draw(); glPopMatrix();
    glPushMatrix();                                   // door opens inwards
    glTranslatef(-0.7f, 0, 3.18f);
    glRotatef(doorAngle, 0, 1, 0);
    door.Draw();
    glPopMatrix();

    place(sofa, -2.1f, 0.0f, 0.0f, 90, 1.4f);

    //place(table, 0.0f, 0.0f, -0.9f, 0, 1.4f);
    woodTex.Use();
    codeTable.draw(0.0f, 0.0f, -0.9f, 0);
    codeChair.draw(0.9f, 0.0f, -0.9f, -90);

    place(bed, -0.9f, 3.0f, 1.7f, 90, 1.4f); 
    place(lamp, 2.45f, 3.0f, 0.1f, 0, 1.4f);

    glPopMatrix();
    glPopClientAttrib();
    glPopAttrib();
}

void StoneHouse::drawTransparent() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    glTranslatef(px, 0, pz);
    glScalef(SW, SH, SW);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(0.6f, 0.85f, 1.0f, 0.35f);

    float windows[2] = { 35.0f, 310.0f };
    for (float w : windows)
    {
        float a = w / DEG, b = (w + 15.0f) / DEG;
        glBegin(GL_QUADS);
        glVertex3f(3.15f * sinf(a), 4, 3.15f * cosf(a));
        glVertex3f(3.15f * sinf(b), 4, 3.15f * cosf(b));
        glVertex3f(3.15f * sinf(b), 5, 3.15f * cosf(b));
        glVertex3f(3.15f * sinf(a), 5, 3.15f * cosf(a));
        glEnd();
    }
    glPopMatrix();
    glPopAttrib();
}

bool StoneHouse::solid(float x, float h, float z) const
{
    float r = sqrtf(x * x + z * z), a = angleOf(x, z);
    if (r >= 3.6f || h >= 6.4f) return false;
    if (h > 5.85f) return true;                                      // flat roof

    bool doorway = fabsf(x) < 0.55f && z > 0 && h < 2.25f && doorAngle > 70;
    if (r > 2.85f) return r < 3.45f && !doorway;                     // wall

    if (r > 1.75f && a >= 100 && a < 250 && h < stepTop(a) + 0.1f) return true;

    bool opening = r > 1.9f && a >= 100 && a < 237.5f;
    if (h > 2.65f && h < 3.15f && !opening) return true;             // upper floor

    if (h > 2.9f && h < 4.0f)                                        // railing
    {
        if (fabsf(r - 1.75f) < 0.15f && a >= 100 && a <= 225) return true;
        if (r > 1.75f && a > 96 && a < 104) return true;
    }

    if (r > 1.55f && a >= 100 && a < 250 && h < stepTop(a) + 0.1f) return true; // ãäÚ ÇÎÊÑÇÞ ÇÓÝá ÇáÏÑÌ 

    // furniture
    if (h < 0.8f && x < -1.75f && fabsf(z) < 0.95f) return true;                             // sofa 
    if (h < 1.6f && fabsf(x) < 0.62f && fabsf(z + 0.9f) < 0.48f) return true;                // table
    if (h < 1.1f && fabsf(x - 0.9f) < 0.3f && fabsf(z + 0.9f) < 0.3f) return true;           // chair áÇäå ÇáãÚÊãÏ ÇáãÑÓæã ÈßæÏ
    if (h > 3 && h < 3.9f && x > -1.8f && x < 0.0f && z > 1.15f && z < 2.25f) return true;   // bed
    if (h > 3 && h < 4.8f && fabsf(x - 2.45f) < 0.3f && fabsf(z - 0.1f) < 0.3f) return true; // lamp
    return false;
}

bool StoneHouse::isBlocked(float x, float y, float z) const
{
    float lx = (x - px) / SW, lz = (z - pz) / SW;
    return solid(lx, y / SH, lz) || solid(lx, (y - 0.9f) / SH, lz);      // head, knees
}

bool StoneHouse::ground(float x, float y, float z, float& outY) const
{
    float lx = (x - px) / SW, lz = (z - pz) / SW;
    float r = sqrtf(lx * lx + lz * lz), a = angleOf(lx, lz);
    if (r > 2.85f || y > 6.0f * SH) return false;

    float feet = (y - EYE) / SH, top = 0;
    float reach = feet + 0.6f / SH;
    if (r > 1.75f && a >= 100 && a < 250 && stepTop(a) <= reach) top = stepTop(a);
    bool opening = r > 1.75f && a >= 100 && a < 237.5f;
    if (!opening && 3.0f <= reach) top = 3.0f;
    outY = top * SH + EYE;
    if (r > 1.55f && a >= 100 && a < 250 && stepTop(a) <= reach) top = stepTop(a);
    return true;
}

float StoneHouse::distanceToDoor(float x, float z) const
{
    float dx = x - px, dz = z - (pz + 3.2f * SW);
    return sqrtf(dx * dx + dz * dz);
}

void StoneHouse::interact(float x, float y, float z)
{
    float lx = (x - px) / SW, lz = (z - pz) / SW;
    if (open && fabsf(lx) < 0.8f && lz > 2.7f && lz < 3.5f && y < 2.4f * SH) return;
    open = !open;
}
