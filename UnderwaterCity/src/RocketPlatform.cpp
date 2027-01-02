#include <windows.h>
#include <GL/gl.h>
#include <cmath>

#include "../include/RocketPlatform.h"
#include "../include/Rocket.h"
#include "../include/RocketControlPanel.h"
#include "../include/math3d.h"

static const float PI = 3.14159265f;
static const float PLATFORM_SCALE = 1.60f;
static const float DECK_TOP = 0.55f;      // main deck, before scaling
static const float DECK_RADIUS = 5.0f;

static bool drawingShadow = false;        // true: ignore the object's colors

// Sets both the current color and the material, so the color is correct
// with lighting on or off, and with GL_COLOR_MATERIAL on or off.
static void SetPlatformColor(float r, float g, float b)
{
    if (drawingShadow)    // keep the black set by drawShadow()
        return;

    GLfloat color[] = { r, g, b, 1.0f };

    glColor3f(r, g, b);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, color);
}

// Cylinder along the Y axis. All faces are counter-clockwise from outside.
static void DrawCylinder(float radius, float bottomY, float topY, int segments = 48)
{
    int i;

    // Sides
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= segments; i++)
    {
        float angle = 2.0f * PI * i / segments;
        float c = cosf(angle);
        float s = sinf(angle);
        float u = (float)i / segments;

        glNormal3f(c, 0.0f, s);
        glTexCoord2f(u, 0.0f);
        glVertex3f(radius * c, bottomY, radius * s);
        glTexCoord2f(u, 1.0f);
        glVertex3f(radius * c, topY, radius * s);
    }
    glEnd();

    // Top cap (angle goes backwards so the face points up)
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(0.0f, topY, 0.0f);
    for (i = segments; i >= 0; i--)
    {
        float angle = 2.0f * PI * i / segments;
        float c = cosf(angle);
        float s = sinf(angle);

        glTexCoord2f(0.5f + 0.5f * c, 0.5f + 0.5f * s);
        glVertex3f(radius * c, topY, radius * s);
    }
    glEnd();

    // Bottom cap (angle goes forwards so the face points down)
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(0.0f, bottomY, 0.0f);
    for (i = 0; i <= segments; i++)
    {
        float angle = 2.0f * PI * i / segments;
        float c = cosf(angle);
        float s = sinf(angle);

        glTexCoord2f(0.5f + 0.5f * c, 0.5f + 0.5f * s);
        glVertex3f(radius * c, bottomY, radius * s);
    }
    glEnd();
}

// Box centered on the origin, with normals
static void DrawPlatformBox(float width, float height, float depth)
{
    float x = width / 2.0f;
    float y = height / 2.0f;
    float z = depth / 2.0f;

    glBegin(GL_QUADS);

    glNormal3f(0.0f, 0.0f, 1.0f);     // front
    glVertex3f(-x, -y, z); glVertex3f(x, -y, z);
    glVertex3f(x, y, z);   glVertex3f(-x, y, z);

    glNormal3f(0.0f, 0.0f, -1.0f);    // back
    glVertex3f(x, -y, -z); glVertex3f(-x, -y, -z);
    glVertex3f(-x, y, -z); glVertex3f(x, y, -z);

    glNormal3f(-1.0f, 0.0f, 0.0f);    // left
    glVertex3f(-x, -y, -z); glVertex3f(-x, -y, z);
    glVertex3f(-x, y, z);   glVertex3f(-x, y, -z);

    glNormal3f(1.0f, 0.0f, 0.0f);     // right
    glVertex3f(x, -y, z);  glVertex3f(x, -y, -z);
    glVertex3f(x, y, -z);  glVertex3f(x, y, z);

    glNormal3f(0.0f, 1.0f, 0.0f);     // top
    glVertex3f(-x, y, z);  glVertex3f(x, y, z);
    glVertex3f(x, y, -z);  glVertex3f(-x, y, -z);

    glNormal3f(0.0f, -1.0f, 0.0f);    // bottom
    glVertex3f(-x, -y, -z); glVertex3f(x, -y, -z);
    glVertex3f(x, -y, z);   glVertex3f(-x, -y, z);

    glEnd();
}

// Circular elevated base with a wider lower rim and a central launch pad
static void DrawBase()
{
    SetPlatformColor(0.10f, 0.28f, 0.42f);
    DrawCylinder(5.25f, 0.0f, 0.15f);       // lower rim

    SetPlatformColor(0.15f, 0.45f, 0.65f);
    DrawCylinder(5.0f, 0.15f, 0.55f);       // main deck

    SetPlatformColor(0.30f, 0.30f, 0.34f);
    DrawCylinder(1.4f, 0.55f, 0.65f);       // launch pad

    SetPlatformColor(0.95f, 0.80f, 0.10f);
    DrawCylinder(1.0f, 0.65f, 0.66f);       // yellow ring

    SetPlatformColor(0.12f, 0.12f, 0.14f);
    DrawCylinder(0.8f, 0.66f, 0.67f);       // dark center
}

static const float COLUMN_DISTANCE = 2.8f;

static float ColumnAngle(int i)
{
    return PI / 4.0f + i * PI / 2.0f;
}

// Four columns, each with a footing, two collars and a cap
static void DrawColumns()
{
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        glTranslatef(COLUMN_DISTANCE * cosf(ColumnAngle(i)), 0.0f,
                     COLUMN_DISTANCE * sinf(ColumnAngle(i)));

        SetPlatformColor(0.95f, 0.45f, 0.10f);
        DrawCylinder(0.25f, 0.55f, 4.35f, 32);

        SetPlatformColor(0.30f, 0.30f, 0.34f);
        DrawCylinder(0.45f, 0.55f, 0.75f, 32);   // footing
        DrawCylinder(0.32f, 1.87f, 2.13f, 32);   // lower collar
        DrawCylinder(0.32f, 3.87f, 4.13f, 32);   // upper collar
        DrawCylinder(0.35f, 4.35f, 4.50f, 32);   // cap

        glPopMatrix();
    }
}

// Horizontal connections only (no diagonals). The center stays open.
static void DrawHorizontalBeams()
{
    const float beamLevels[] = { 2.0f, 4.0f };
    const float beamThickness = 0.18f;

    SetPlatformColor(0.95f, 0.45f, 0.10f);

    for (int level = 0; level < 2; level++)
    {
        for (int i = 0; i < 4; i++)
        {
            float x1 = COLUMN_DISTANCE * cosf(ColumnAngle(i));
            float z1 = COLUMN_DISTANCE * sinf(ColumnAngle(i));
            float x2 = COLUMN_DISTANCE * cosf(ColumnAngle(i + 1));
            float z2 = COLUMN_DISTANCE * sinf(ColumnAngle(i + 1));

            float dx = x2 - x1;
            float dz = z2 - z1;
            float length = sqrtf(dx * dx + dz * dz);

            glPushMatrix();
            glTranslatef((x1 + x2) / 2.0f, beamLevels[level], (z1 + z2) / 2.0f);
            glRotatef(atan2f(-dz, dx) * 180.0f / PI, 0.0f, 1.0f, 0.0f);
            DrawPlatformBox(length, beamThickness, beamThickness);
            glPopMatrix();
        }
    }
}

void RocketPlatform::init()
{
}

void RocketPlatform::draw() const
{
    // All seabed shadows come before the solid objects (depth test is off)
    drawShadow(0.0f, true);          // 0 = seabed height

    if (panel != nullptr)
        panel->drawShadow();

    if (rocket != nullptr)
        rocket->drawShadow(0.0f);    // 0 = seabed height

    // Save the states we change, and restore them at the end
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT);

    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(PLATFORM_SCALE, PLATFORM_SCALE, PLATFORM_SCALE);

    DrawBase();

    glPopMatrix();

    // Deck shadows go after the deck (depth test is off) and before the
    // columns (so they cover them). The stencil is cleared first, because
    // the seabed shadows already marked pixels that the deck now covers.
    glClear(GL_STENCIL_BUFFER_BIT);

    float deckY = y + PLATFORM_SCALE * DECK_TOP;

    drawShadow(deckY, false);        // columns and beams

    if (rocket != nullptr)
        rocket->drawDeckShadow(deckY, x, z,
                               PLATFORM_SCALE * DECK_RADIUS);

    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(PLATFORM_SCALE, PLATFORM_SCALE, PLATFORM_SCALE);

    DrawColumns();
    DrawHorizontalBeams();

    glPopMatrix();
    glPopAttrib();
}

void RocketPlatform::drawShadow(float planeY, bool withBase) const
{
    // Same as sunDirection in Environment.cpp (w = 0: directional)
    const M3DVector4f sunDirection = { 0.3f, 1.0f, 0.5f, 0.0f };

    // 1. Three points on the receiving plane (normal points up)
    M3DVector3f p1 = { 0.0f, planeY, 1.0f };
    M3DVector3f p2 = { 1.0f, planeY, 0.0f };
    M3DVector3f p3 = { 0.0f, planeY, 0.0f };

    // 2. Plane equation, then the shadow matrix
    M3DVector4f planeEq;
    M3DMatrix44f shadowMat;
    m3dGetPlaneEquation(planeEq, p1, p2, p3);
    m3dMakePlanarShadowMatrix(shadowMat, planeEq, sunDirection);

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
    drawingShadow = true;

    // Same transformations and geometry as draw()
    glTranslatef(x, y, z);
    glScalef(PLATFORM_SCALE, PLATFORM_SCALE, PLATFORM_SCALE);

    if (withBase)
        DrawBase();

    DrawColumns();
    DrawHorizontalBeams();

    drawingShadow = false;
    glPopMatrix();
    glPopAttrib();
}

// ==================================================
// COLLISION (same dimensions as the drawing code above)
// ==================================================

void RocketPlatform::getColliders(std::vector<Collider>& out) const
{
    Vec3 origin = { x, y, z };

    // Rim, deck, pad, ring and center as one stepped profile (radius, height)
    const Point2 base[] = {
        { 0.0f, 0.0f },  { 8.40f, 0.0f }, { 8.40f, 0.24f }, { 8.0f, 0.24f },
        { 8.0f, 0.88f }, { 2.24f, 0.88f }, { 2.24f, 1.04f },  { 1.60f, 1.04f },
        { 1.60f, 1.056f }, { 1.28f, 1.056f }, { 1.28f, 1.072f },  { 0.0f, 1.072f } };

    out.push_back(MakeLathe(origin, base, 12));

    // Column with footing, two collars and cap
    const Point2 column[] = {
        { 0.0f, 0.88f },  { 0.72f, 0.88f }, { 0.72f, 1.20f }, { 0.40f, 1.20f },
        { 0.40f, 2.992f }, { 0.512f, 2.992f }, { 0.512f, 3.408f }, { 0.40f, 3.408f },
        { 0.40f, 6.192f }, { 0.512f, 6.192f }, { 0.512f, 6.608f }, { 0.40f, 6.608f },
        { 0.40f, 6.96f }, { 0.56f, 6.96f }, { 0.56f, 7.20f }, { 0.0f, 7.20f } };

    for (int i = 0; i < 4; i++)
    {
        float x1 = PLATFORM_SCALE * COLUMN_DISTANCE * cosf(ColumnAngle(i));
        float z1 = PLATFORM_SCALE * COLUMN_DISTANCE * sinf(ColumnAngle(i));
        float x2 = PLATFORM_SCALE * COLUMN_DISTANCE * cosf(ColumnAngle(i + 1));
        float z2 = PLATFORM_SCALE * COLUMN_DISTANCE * sinf(ColumnAngle(i + 1));

        Vec3 foot = { x + x1, y, z + z1 };
        out.push_back(MakeLathe(foot, column, 16));

        // The two beams from this column to the next one
        float dx = x2 - x1;
        float dz = z2 - z1;
        float length = sqrtf(dx * dx + dz * dz);
        float yaw = atan2f(-dz, dx) * 180.0f / PI;

        for (int level = 0; level < 2; level++)
        {
            Vec3 mid = { x + (x1 + x2) / 2.0f, y + PLATFORM_SCALE * (level == 0 ? 2.0f : 4.0f),
                         z + (z1 + z2) / 2.0f };
            out.push_back(MakeBox(mid, yaw, length, 0.288f, 0.288f));
        }
    }
}