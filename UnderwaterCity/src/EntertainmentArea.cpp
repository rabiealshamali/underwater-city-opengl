#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "../include/EntertainmentArea.h"

namespace
{
    const float PI = 3.14159265f;

    // Move the whole area here if it collides with a teammate's part.
    // Both halves stay at least 6 units away from the roads (the X and Z axes).
    const float AREA_OFFSET_X = -17.0f;
    const float AREA_OFFSET_Z = -8.0f;

    const float MERRY_X = -24.0f, MERRY_Z = -26.0f;
    const float SWING_PIVOT_HEIGHT = 4.6f;

    // Same order as ModelId.
    const char* MODEL_FILES[] =
    {
        "models/EntertainmentArea/Entrance/EntranceArch.3ds",
        "models/EntertainmentArea/Playground/MerryGoRound.3ds",
        "models/EntertainmentArea/Playground/SwingSet.3ds",
        "models/EntertainmentArea/Playground/SeaBench.3ds",
        "models/EntertainmentArea/Playground/SeaLamp.3ds",
        "models/EntertainmentArea/CoralFields/BranchCoral_01.3ds",
        "models/EntertainmentArea/CoralFields/BranchCoral_02.3ds",
        "models/EntertainmentArea/CoralFields/FanCoral.3ds",
        "models/EntertainmentArea/CoralFields/BrainCoral.3ds",
        "models/EntertainmentArea/CoralFields/SeaPlant_01.3ds",
        "models/EntertainmentArea/CoralFields/SeaPlant_02.3ds",
        "models/EntertainmentArea/CoralFields/SeaRock_01.3ds",
        "models/EntertainmentArea/CoralFields/SeaRock_02.3ds",
        "models/EntertainmentArea/CoralFields/CoralMushroom.3ds",
        "models/EntertainmentArea/CoralFields/Jellyfish.3ds"
    };

    // A flat strip of walking path between two points on the ground.
    void pathStrip(float x1, float z1, float x2, float z2, float width)
    {
        float dx = x2 - x1, dz = z2 - z1;
        float length = sqrtf(dx * dx + dz * dz);
        float sx = -dz / length * width * 0.5f;
        float sz = dx / length * width * 0.5f;
        int pieces = (int)(length / 2.0f) + 1;   // small quads keep the fog correct

        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= pieces; ++i)
        {
            float t = (float)i / pieces;
            glVertex3f(x1 + dx * t - sx, 0.02f, z1 + dz * t - sz);
            glVertex3f(x1 + dx * t + sx, 0.02f, z1 + dz * t + sz);
        }
        glEnd();
    }
}

EntertainmentArea::EntertainmentArea() : time(0.0f)
{
}

void EntertainmentArea::init()
{
    for (int i = 0; i < MODEL_COUNT; ++i)
    {
        char path[80];                       // Load() needs a writable char*
        strcpy_s(path, sizeof(path), MODEL_FILES[i]);

        FILE* test = fopen(path, "rb");      // Load() crashes on a missing file
        if (test == NULL)
        {
            OutputDebugStringA("EntertainmentArea: missing model: ");
            OutputDebugStringA(path);
            OutputDebugStringA("\n");
            models[i].visible = false;
            continue;
        }
        fclose(test);
        models[i].Load(path);
    }
}

void EntertainmentArea::update(float dt)
{
    time += dt;

    // Merry-go-round: every object named "rot..." turns around the model's Y axis.
    Model_3DS& merry = models[MERRY];
    for (int i = 0; i < merry.numObjects; ++i)
        if (strncmp(merry.Objects[i].name, "rot", 3) == 0)
            merry.Objects[i].rot.y = fmodf(time * 25.0f, 360.0f);

    // Swings: rotate each seat around the beam instead of around the ground.
    Model_3DS& swing = models[SWING];
    for (int i = 0; i < swing.numObjects; ++i)
    {
        Model_3DS::Object& part = swing.Objects[i];
        if (strncmp(part.name, "seat", 4) != 0)
            continue;

        float phase = (part.name[4] == 'A') ? 0.0f : 2.2f;
        float degrees = 18.0f * sinf(time * 1.8f + phase);
        float radians = degrees * PI / 180.0f;

        part.rot.x = degrees;
        part.pos.y = SWING_PIVOT_HEIGHT * (1.0f - cosf(radians));
        part.pos.z = -SWING_PIVOT_HEIGHT * sinf(radians);
    }
}

void EntertainmentArea::place(ModelId id, float x, float z, float angle, float size) const
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(angle, 0.0f, 1.0f, 0.0f);

    if (id == PLANT1 || id == PLANT2)        // gentle sway in the current
        glRotatef(4.0f * sinf(time * 1.3f + x + z), 0.0f, 0.0f, 1.0f);

    glScalef(size, size, size);
    models[id].Draw();
    glPopMatrix();
}

void EntertainmentArea::drawPaths() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POLYGON_BIT);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_POLYGON_OFFSET_FILL);        // no flickering against the sea floor
    glPolygonOffset(-2.0f, -2.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);

    glColor3f(0.93f, 0.62f, 0.55f);          // amusement area
    pathStrip(-19.0f, -6.0f, -19.0f, -18.0f, 4.0f);
    pathStrip(-6.0f, -18.0f, -32.0f, -18.0f, 3.2f);

    glColor3f(0.55f, 0.78f, 0.75f);          // coral fields
    pathStrip(6.0f, -18.0f, 32.0f, -18.0f, 3.2f);
    pathStrip(19.0f, -8.0f, 19.0f, -34.0f, 2.6f);

    glPopAttrib();
}

void EntertainmentArea::drawAmusement() const
{
    place(ARCH, -19.0f, -8.0f);
    place(MERRY, MERRY_X, MERRY_Z);
    place(SWING, -11.5f, -27.0f, -35.0f);

    place(BENCH, -12.0f, -14.5f, 0.0f);      // facing the path
    place(BENCH, -26.0f, -14.5f, 0.0f);
    place(BENCH, -17.0f, -31.0f, -30.0f);

    place(LAMP, -22.0f, -10.0f, 0.0f);       // arm points towards the path
    place(LAMP, -16.0f, -10.0f, 180.0f);
    place(LAMP, -9.0f, -21.0f, 90.0f);
    place(LAMP, -31.0f, -21.0f, 45.0f);

    // Small coral, rocks and plants around the playground edge.
    place(BRANCH1, -32.0f, -12.0f, 20.0f, 0.8f);
    place(BRANCH2, -8.0f, -33.0f, 0.0f, 0.8f);
    place(BRAIN, -32.0f, -30.0f, 0.0f, 0.8f);
    place(FAN, -24.0f, -35.0f, 10.0f, 0.9f);
    place(ROCK1, -33.0f, -24.0f, 70.0f);
    place(ROCK2, -13.0f, -36.0f, 15.0f);
    place(ROCK1, -8.0f, -8.0f, 0.0f, 0.6f);
    place(MUSHROOM, -29.0f, -8.0f, 0.0f, 0.8f);
    place(PLANT1, -31.0f, -34.0f);
    place(PLANT2, -34.0f, -15.0f, 40.0f);
    place(PLANT2, -8.0f, -26.0f);
    place(PLANT1, -18.0f, -36.0f, 80.0f);
}

void EntertainmentArea::drawCoralFields() const
{
    struct Item { ModelId id; float x, z, angle, size; };
    static const Item garden[] =
    {
        // front-left bed
        { BRANCH2, 11, -12, 0, 1.0f },    { BRAIN, 14.5f, -10, 30, 0.8f },  { PLANT2, 9, -9, 0, 1.0f },
        { MUSHROOM, 15, -14.5f, 0, 0.9f },{ ROCK1, 9, -15, 40, 0.7f },      { PLANT1, 12.5f, -15.5f, 0, 0.8f },
        // front-right bed
        { FAN, 24, -12, -20, 1.1f },      { BRANCH1, 29, -10, 0, 1.1f },    { ROCK2, 32, -14, 60, 1.0f },
        { PLANT1, 27, -14.5f, 0, 1.0f },  { BRAIN, 23, -8, 0, 0.7f },       { PLANT2, 31, -8, 70, 1.1f },
        // back-left bed
        { ROCK2, 10, -30, -25, 1.3f },    { BRANCH1, 14, -25, 80, 1.2f },   { FAN, 11, -23, 40, 0.9f },
        { BRAIN, 15, -32, 0, 1.2f },      { PLANT1, 8, -35, 0, 1.3f },      { PLANT2, 15.5f, -22, 0, 0.9f },
        { MUSHROOM, 9, -26, 120, 0.8f },  { BRANCH2, 13, -36, 30, 1.1f },
        // back-right bed
        { BRANCH2, 25, -26, 50, 1.4f },   { ROCK1, 30, -31, 0, 1.6f },      { FAN, 24, -34, 0, 1.4f },
        { MUSHROOM, 23, -22, 200, 1.1f }, { BRAIN, 29, -23, 90, 1.0f },     { BRANCH1, 32, -26, 10, 0.9f },
        { PLANT1, 27, -35, 0, 1.2f },     { PLANT2, 22.5f, -29, 0, 1.2f },  { PLANT1, 33, -36, 0, 1.0f }
    };

    for (const Item& item : garden)
        place(item.id, item.x, item.z, item.angle, item.size * 1.3f);   // 1.3 = garden scale

    for (int i = 0; i < 4; ++i)              // floating jellyfish
    {
        float phase = i * 1.7f;
        glPushMatrix();
        glTranslatef(12.0f + i * 6.0f + sinf(time * 0.3f + phase),
                     6.0f + (i % 2) * 2.0f + 0.7f * sinf(time + phase),
                     -20.0f - (i % 3) * 6.0f);
        float pulse = 0.06f * sinf(time * 2.5f + phase);
        glScalef(0.9f - pulse, 0.9f + pulse, 0.9f - pulse);
        models[JELLY].Draw();
        glPopMatrix();
    }
}

void EntertainmentArea::draw() const
{
    // Save state: Model_3DS leaves textures and client arrays enabled.
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);

    glEnable(GL_NORMALIZE);                  // keeps lighting right after glScalef
    glEnable(GL_CULL_FACE);                  // thin plants/fans have two sides
    // texture.cpp switches to GL_REPLACE globally, which ignores lighting.
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(AREA_OFFSET_X, 0.0f, AREA_OFFSET_Z);

    drawPaths();
    glColor3f(1.0f, 1.0f, 1.0f);
    drawAmusement();
    drawCoralFields();

    glPopMatrix();
    glPopClientAttrib();
    glPopAttrib();
}

//void EntertainmentArea::drawTransparent() const
//{
//    static const float sources[][2] = { { -24, -35 }, { -7, -12 }, { 11, -28 }, { 27, -18 }, { 30, -31 } };
//
//    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_POINT_BIT);
//    glDisable(GL_LIGHTING);
//    glDisable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//    glEnable(GL_POINT_SMOOTH);
//    glDepthMask(GL_FALSE);
//    glPointSize(5.0f);
//
//    glBegin(GL_POINTS);
//    for (int s = 0; s < 5; ++s)
//        for (int i = 0; i < 8; ++i)
//        {
//            float height = fmodf(time * 1.2f + i * 1.1f + s, 9.0f);
//            glColor4f(0.85f, 0.97f, 1.0f, 0.8f * (1.0f - height / 9.0f));
//            glVertex3f(AREA_OFFSET_X + sources[s][0] + 0.3f * sinf(height * 3.0f + i),
//                       0.3f + height,
//                       AREA_OFFSET_Z + sources[s][1] + 0.3f * cosf(height * 2.0f + i));
//        }
//    glEnd();
//
//    glPopAttrib();
//}
