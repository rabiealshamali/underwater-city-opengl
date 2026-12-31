#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include "../include/RockHouse.h"

static const float R = 6.0f;       // dome radius
static const float DEPTH = 2.4f;   // depth of the concave floor
static const float EYE = 1.4f;

// height of the concave floor at (x,z) from the center
static float floorY(float x, float z)
{
    float k = 1.0f - (x * x + z * z) / (R * R);
    return k > 0 ? -DEPTH * sqrtf(k) : 0.0f;
}

RockHouse::RockHouse(float x, float z) : px(x), pz(z), angle(0), open(false) {}

void RockHouse::init()
{
    rock.LoadBMP("models/rock_house/rock.bmp");
    wood.LoadBMP("models/spongebob_house/06_warm_wood.bmp");
    char t[] = "models/rock_house/tv.3ds";
    char b[] = "models/spongebob_house/bed.3ds";
    tv.Load(t);
    bed.Load(b);
	screens[0].LoadBMP("models/rock_house/tv_screen.bmp"); // default screen on tv
    screens[1].LoadBMP("models/rock_house/channel2.bmp"); 
    screens[2].LoadBMP("models/rock_house/channel3.bmp");
    screens[3].LoadBMP("models/rock_house/black.bmp");
}

void RockHouse::update(float dt)
{
    float target = open ? 75.0f : 0.0f, step = 60.0f * dt;
    if (angle < target) angle = fminf(angle + step, target);
    else                angle = fmaxf(angle - step, target);
}

// gluSphere cut by a clipping plane
void RockHouse::halfSphere(bool top) const
{
    GLdouble plane[4] = { 0, top ? 1.0 : -1.0, 0, 0.001 };
    glClipPlane(GL_CLIP_PLANE0, plane);
    glEnable(GL_CLIP_PLANE0);

    GLUquadric* q = gluNewQuadric();
    gluQuadricTexture(q, GL_TRUE);
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);       // sphere poles up and down
    gluSphere(q, R, 40, 40);
    glPopMatrix();
    gluDeleteQuadric(q);

    glDisable(GL_CLIP_PLANE0);
}

void RockHouse::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(px, 0, pz);

    rock.Use();                    // concave floor
    glPushMatrix();
    glScalef(1, DEPTH / R, 1);
    halfSphere(false);
    glPopMatrix();

    glPushMatrix();                // dome, hinge at the back (-z)
    glTranslatef(0, 0, -R);
    glRotatef(-angle, 1, 0, 0);
    glTranslatef(0, 0, R);
    halfSphere(true);
    glPopMatrix();

    glPushMatrix();                // TV
    glTranslatef(-0.65f, floorY(0, -1.8f) + 0.5f, -1.8f);
    glScalef(1.3f, 1.0f, 1.0f);
    tv.Draw();

    screens[tvOn ? channel : 3].Use();
   

    glBegin(GL_QUADS);              // ÔÇÔÉ ÃãÇã ÔÇÔÉ ÇáãæÏíá ÈÞáíá
    glTexCoord2f(0, 0); glVertex3f(0, 0, 0.01f);
    glTexCoord2f(1, 0); glVertex3f(1, 0, 0.01f);
    glTexCoord2f(1, 1); glVertex3f(1, 1, 0.01f);
    glTexCoord2f(0, 1); glVertex3f(0, 1, 0.01f);
    glEnd();


    glPopMatrix();

    glPushMatrix();                // bed
    glTranslatef(-1.5f, floorY(-1.5f, 0), 0);
    glScalef(1.4f, 1.4f, 1.4f);
    bed.Draw();
    glPopMatrix();

    wood.Use();                    // table and chairs drawn by code
    table.draw(0.6f, floorY(0.6f, -0.1f), -0.1f, 0);
    chair.draw(0.6f, floorY(0.6f, 0.8f), 0.8f, 180);
    chair.draw(1.55f, floorY(1.55f, -0.1f), -0.1f, -90);

    glPopMatrix();
    glPopClientAttrib();
    glPopAttrib();
}

bool RockHouse::isBlocked(float x, float y, float z) const
{
    float lx = x - px, lz = z - pz;

    if (angle < 45.0f)             // closed dome is a wall
    {
        float d = sqrtf(lx * lx + y * y + lz * lz);
        if (d > R - 0.25f && d < R + 0.25f) return true;
    }
    if (y > 1.8f) return false;
    if (fabsf(lx + 1.5f) < 0.55f && fabsf(lz) < 0.9f) return true;          // bed
    if (fabsf(lx - 0.6f) < 0.6f && fabsf(lz + 0.1f) < 0.45f) return true;   // table
    if (fabsf(lx) < 0.95f && fabsf(lz + 1.85f) < 0.35f) return true;        // tv
    if (fabsf(lx - 0.6f) < 0.4f && fabsf(lz - 0.8f) < 0.4f) return true;    // chair 1
    if (fabsf(lx - 1.55f) < 0.4f && fabsf(lz + 0.1f) < 0.4f) return true;   // chair 2
    return false;
}

bool RockHouse::ground(float x, float y, float z, float& outY) const
{
    float lx = x - px, lz = z - pz;
    if (lx * lx + lz * lz > R * R || y > 2.5f) return false;
    outY = floorY(lx, lz) + EYE;
    return true;
}

float RockHouse::distanceToDoor(float x, float z) const
{
    float d = sqrtf((x - px) * (x - px) + (z - pz) * (z - pz)) - R;
    return d > 0 ? d : 0;
}

void RockHouse::interact(float x, float y, float z)
{
    float d = sqrtf((x - px) * (x - px) + y * y + (z - pz) * (z - pz));
    if (open && d > R - 0.5f && d < R + 0.5f) return;   // don't close on the camera
    open = !open;
}
