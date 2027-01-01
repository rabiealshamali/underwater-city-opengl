#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include <cstdio>

#include "../include/Rocket.h"
#include "../include/math3d.h"
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
static const float PI = 3.14159265f;

// Same as sunDirection in Environment.cpp (w = 0: directional)
static const M3DVector4f SUN_DIRECTION = { 0.3f, 1.0f, 0.5f, 0.0f };
static const float ROCKET_SCALE = 1.50f;

// Launch settings
static const float IGNITION_TIME  = 1.5f;   // flame only, no movement (s)
static const float ACCELERATION   = 1.5f;   // units per second squared
static const float SWAY_START     = 4.0f;   // climb needed to clear the columns
static const float SWAY_RAMP      = 4.0f;   // distance over which sway grows
static const float SWAY_AMPLITUDE = 1.5f;
static const float SWAY_FREQUENCY = 0.4f;   // Hz
static const float FLAME_FREQUENCY = 8.0f;  // Hz
static const float FLAME_LENGTH   = 3.0f;
static const float MAX_HEIGHT     = 80.0f;  // hidden above this
static const float TILT_STRENGTH  = 1.0f;   // 1 = nose follows the path exactly
static const float PIVOT_HEIGHT   = 5.25f;   // rocket turns around its middle

// Model_3DS::Load() crashes if the file is missing, so check first
static void LoadModel(Model_3DS& model, const char* filename)
{
    FILE* file = fopen(filename, "rb");

    if (file == NULL)
    {
        MessageBoxA(NULL, filename, "Rocket model not found", MB_OK | MB_ICONWARNING);
        return;
    }

    fclose(file);

    char name[80];                    // Load() needs a writable string
    snprintf(name, sizeof(name), "%s", filename);
    model.Load(name);
}

void Rocket::init()
{
    // The loader reads each texture from the same folder as the model
    LoadModel(body, "models/rocket/rocket.3ds");
    LoadModel(glass, "models/rocket/rocket_glass.3ds");
    reset();
}

void Rocket::reset()
{
    PlaySoundA(NULL, NULL, 0);
    launched = false;
    time = 0.0f;
    height = 0.0f;
    sway = 0.0f;
    tilt = 0.0f;
}

void Rocket::launch()
{
    if (launched)
        return;

    reset();
    launched = true;

    PlaySoundA("sounds/launch.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
}

LaunchPhase Rocket::phase() const
{
    if (!launched)
        return PHASE_READY;

    if (height <= 0.0f)
        return PHASE_IGNITION;

    if (height < SWAY_START)
        return PHASE_LAUNCH;

    return PHASE_FLIGHT;
}

void Rocket::update(float dt)
{
    if (!launched || height > MAX_HEIGHT)
        return;

    time += dt;

    float t = time - IGNITION_TIME;

    if (t <= 0.0f)
        return;

    // Uniform acceleration: h = a * t^2 / 2
    height = 0.5f * ACCELERATION * t * t;

    // Sine-wave path, only after the rocket has cleared the platform
    float r = (height - SWAY_START) / SWAY_RAMP;

    if (r < 0.0f) r = 0.0f;
    if (r > 1.0f) r = 1.0f;

    // Smooth start and end, so the lean never jumps
    float ramp = r * r * (3.0f - 2.0f * r);
    float rampSlope = 6.0f * r * (1.0f - r) / SWAY_RAMP;   // d(ramp)/d(height)

    float w = 2.0f * PI * SWAY_FREQUENCY;

    sway = SWAY_AMPLITUDE * ramp * sinf(w * t);

    // Velocity = derivative of the position
    float vy = ACCELERATION * t;
    float vx = SWAY_AMPLITUDE * (rampSlope * vy * sinf(w * t) +
                                 ramp * w * cosf(w * t));

    // Lean by the angle between the velocity and straight up
    tilt = TILT_STRENGTH * atan2f(vx, vy) * 180.0f / PI;
}

// A cone pointing down from the nozzle
static void DrawCone(float radius, float length, float r, float g, float b)
{
    const int segments = 24;

    glBegin(GL_TRIANGLE_FAN);
    glColor4f(r, g, b, 0.0f);                 // faded tip
    glVertex3f(0.0f, -length, 0.0f);
    glColor4f(r, g, b, 0.8f);                 // bright base

    for (int i = 0; i <= segments; i++)
    {
        float a = 2.0f * PI * i / segments;
        glVertex3f(radius * cosf(a), 0.0f, radius * sinf(a));
    }

    glEnd();
}

void Rocket::drawFlame() const
{
    float pulse = sinf(2.0f * PI * FLAME_FREQUENCY * time);
    float grow = time / IGNITION_TIME;

    if (grow > 1.0f) grow = 1.0f;

    float length = FLAME_LENGTH * grow * (1.0f + 0.2f * pulse);
    float radius = 0.5f * (1.0f + 0.1f * pulse);

    // Near the pad the flame cannot go through it: shorten and spread it
    float space = height + 0.08f;

    if (length > space)
    {
        // More spread the closer the nozzle is to the pad
        radius *= 1.0f + 2.5f * grow * (1.0f - space / length);
        length = space;
    }

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT |
                 GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);        // additive glow
    glDepthMask(GL_FALSE);

    glPushMatrix();
    glTranslatef(0.0f, 0.08f, 0.0f);          // bottom of the nozzle
    DrawCone(radius, length, 1.0f, 0.40f, 0.05f);
    DrawCone(radius * 0.55f, length * 0.65f, 1.0f, 0.90f, 0.30f);
    glPopMatrix();

    glPopAttrib();
}

// Shared by the rocket and its shadow, so they always move together
void Rocket::applyTransforms() const
{
    glTranslatef(x + sway, y + height, z);
    glScalef(ROCKET_SCALE, ROCKET_SCALE, ROCKET_SCALE);

    // Rotate around the middle of the rocket, not around its bottom.
    // A negative angle around Z leans the nose toward +X.
    glTranslatef(0.0f, PIVOT_HEIGHT, 0.0f);
    glRotatef(-tilt, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -PIVOT_HEIGHT, 0.0f);
}

void Rocket::drawShadow(float planeY) const
{
    if (height > MAX_HEIGHT)
        return;

    // 1. Three points on the receiving plane (normal points up)
    M3DVector3f p1 = { 0.0f, planeY, 1.0f };
    M3DVector3f p2 = { 1.0f, planeY, 0.0f };
    M3DVector3f p3 = { 0.0f, planeY, 0.0f };

    // 2. Plane equation, then the shadow matrix
    M3DVector4f planeEq;
    M3DMatrix44f shadowMat;
    m3dGetPlaneEquation(planeEq, p1, p2, p3);
    m3dMakePlanarShadowMatrix(shadowMat, planeEq, SUN_DIRECTION);

    // 3. Soft shadow, without depth test, lighting or texture
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
                 GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    // Black stays black even if a model turns its texture back on
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // Transparent black: the last number is the darkness (0 to 1)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.4f);

    // Stencil: darken each pixel only once, even where parts overlap
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_EQUAL, 0, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_INCR);

    // 4. Flatten everything drawn next onto the plane
    glPushMatrix();
    glMultMatrixf(shadowMat);
    applyTransforms();

    body.Draw();
    glass.Draw();

    glPopMatrix();
    glPopAttrib();

    // Model_3DS::Draw() leaves these arrays enabled
    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
}

void Rocket::drawDeckShadow(float deckY, float centerX, float centerZ, float radius) const
{
    const float noseHeight = 10.74f;   // same as in getColliders()
    const float margin = 1.0f;         // width of the nose

    // Where the shadow of the nose lands on the deck plane
    float h = y + height + noseHeight - deckY;
    float dx = x + sway - h * SUN_DIRECTION[0] / SUN_DIRECTION[1] - centerX;
    float dz = z - h * SUN_DIRECTION[2] / SUN_DIRECTION[1] - centerZ;

    if (sqrtf(dx * dx + dz * dz) + margin <= radius)
        drawShadow(deckY);
}

void Rocket::draw() const
{
    if (height > MAX_HEIGHT)
        return;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
                 GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // LoadTexture() leaves GL_REPLACE on, which would remove all shading
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    GLfloat white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glPushMatrix();
    applyTransforms();

    body.Draw();

    if (launched)
        drawFlame();

    // Glass goes last: blended, and without writing depth
    GLfloat clear[] = { 1.0f, 1.0f, 1.0f, 0.28f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, clear);
    glColor4f(1.0f, 1.0f, 1.0f, 0.28f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glass.Draw();

    glPopMatrix();
    glPopAttrib();

    // Model_3DS::Draw() leaves these arrays enabled
    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
}

// ==================================================
// COLLISION
// Sizes measured from models/rocket/rocket.3ds and rocket_glass.3ds.
// Update them if the model changes.
// ==================================================

void Rocket::getColliders(std::vector<Collider>& out) const
{
    if (height > MAX_HEIGHT)    // not drawn any more
        return;

    // Same position that draw() uses
    Vec3 pos = { x + sway, y + height, z };

    // Body and nose: side profile (radius, height)
    const Point2 body[] = {
        { 0.0f, 0.0f },   { 1.38f, 0.0f },  { 1.38f, 8.625f }, { 1.29f, 9.375f },
        { 0.96f, 10.125f }, { 0.555f, 10.50f }, { 0.12f, 10.74f }, { 0.0f, 10.74f } };

    // One fin: (distance from the axis, height)
    const Point2 fin[] = {
        { 1.275f, 0.0f },  { 2.415f, 0.0f },  { 2.325f, 0.825f },
        { 1.35f, 2.775f }, { 1.275f, 2.775f } };

    size_t first = out.size();

    out.push_back(MakeLathe(pos, body, 8));

    for (int i = 0; i < 4; i++)    // fins point along the diagonals
        out.push_back(MakePrism(pos, 45.0f + 90.0f * i, fin, 5, 0.05f));

    for (size_t i = first; i < out.size(); i++)
    {
        out[i].tilt = tilt;
        out[i].pivotY = PIVOT_HEIGHT;
    }
}