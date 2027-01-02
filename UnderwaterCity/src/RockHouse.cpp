#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include "../include/RockHouse.h"
#include "../include/math3d.h"
static const float scaleRock = 1.4f;                       // scale of the rock house
static const float R = 6.0f * scaleRock;       // dome radius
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
    light.begin(
        px,
        pz,
        R,
        0.15f + 0.6f * angle / 75.0f
    );
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(px, 0, pz);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);   // door faces the road

    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, 1);
    if (tvOn)
    {
        const float c[3][3] = { {0.3f,0.6f,1.0f}, {0.4f,0.4f,0.9f}, {0.9f,0.8f,0.7f} };
        // ÊÝÚíá ÖæÁ ÇáÊáÝÇÒ ãÈÇÔÑÉ ÚÈÑ OpenGL áíßæä ãÓÊÞáÇð Úä ÅØÝÇÁ ÇááãÈÉ ÈÒÑ L
        GLfloat pos[] = { 0.0f, floorY(0, -1.3f) + 1.0f, -1.3f, 1.0f };
        GLfloat diff[] = { c[channel][0], c[channel][1], c[channel][2], 1.0f };
        GLfloat spec[] = { c[channel][0] * 0.5f, c[channel][1] * 0.5f, c[channel][2] * 0.5f, 1.0f };
        GLfloat amb[] = { 0.0f, 0.0f, 0.0f, 1.0f };

        glEnable(GL_LIGHT2);
        glLightfv(GL_LIGHT2, GL_POSITION, pos);
        glLightfv(GL_LIGHT2, GL_DIFFUSE, diff);
        glLightfv(GL_LIGHT2, GL_SPECULAR, spec);
        glLightfv(GL_LIGHT2, GL_AMBIENT, amb);
        glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.12f);
        glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.04f);
    }
    else
    {
        glDisable(GL_LIGHT2);
    }


    rock.Use();                    // concave floor
    glPushMatrix();
    glScalef(1, DEPTH / R, 1);
    halfSphere(false);
    glPopMatrix();

    glPushMatrix();                // dome, hinge at the back (-z)
    glTranslatef(0, 0, -R);
    glRotatef(-angle, 1, 0, 0);
    glTranslatef(0, 0, R);
    light.spot(GL_LIGHT1, 0.6f, 2.4f, -0.1f, 0, -1, 0, 60, 1.0f, 0.55f, 0.2f);
    light.bulb(0.0f, 5.5f, -0.1f, 0.22f);
    halfSphere(true);
    glPopMatrix();

    glPushMatrix();                // TV
    glTranslatef(-0.65f, floorY(0, -1.8f) + 0.5f, -1.8f);
    glScalef(1.3f, 1.0f, 1.0f);
    tv.Draw();
    glDisable(GL_LIGHTING);        // ÇáÔÇÔÉ ÊÖíÁ ÈäÝÓåÇ
    screens[tvOn ? channel : 3].Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(0, 0, 0.01f);
    glTexCoord2f(1, 0); glVertex3f(1, 0, 0.01f);
    glTexCoord2f(1, 1); glVertex3f(1, 1, 0.01f);
    glTexCoord2f(0, 1); glVertex3f(0, 1, 0.01f);
    glEnd();
    glEnable(GL_LIGHTING);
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

    // [ÇáÊÚÏíá 2]: ÍÐÝ ßÊáÉ ÇáÝÇäæÓ ÇáÞÏíãÉ æÇÓÊÈÏÇáåÇ ÈÏÇáÉ light.bulb
    // ÊÊæáì ÑÓã ÇáãÕÈÇÍ æÊÛííÑ ÍÇáÊå (ÑãÇÏí/ãÊæåÌ) ÈÒÑ L æáæäå ÈÒÑ K ÊáÞÇÆíÇð


    glPopMatrix();
    glPopClientAttrib();
    glPopAttrib();
    shadow();
    light.end();                   // ÃÎíÑÇð
   
}

bool RockHouse::ground(float x, float y, float z, float& outY) const
{
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
    float lx = x - px, lz = z - pz;
    if (lx * lx + lz * lz > R * R || y > 2.5f) return false;
    outY = floorY(lx, lz) + EYE;
    return true;
}

float RockHouse::distanceToDoor(float x, float z) const
{
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
    float d = sqrtf((x - px) * (x - px) + (z - pz) * (z - pz)) - R;
    return d > 0 ? d : 0;
}

void RockHouse::interact(float x, float y, float z)
{
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
    float d = sqrtf((x - px) * (x - px) + y * y + (z - pz) * (z - pz));
    if (open && d > R - 0.5f && d < R + 0.5f) return;   // don't close on the camera
    open = !open;
}

// ======================================
// Collision (the house is turned 180 degrees)
// ======================================
void RockHouse::getColliders(std::vector<Collider>& out) const
{
    Point2 shell[18];
    for (int i = 0; i < 9; i++)
    {
        float a = i * 3.14159265f / 16.0f;
        shell[i] = { (R + 0.15f) * cosf(a), (R + 0.15f) * sinf(a) };
        shell[17 - i] = { (R - 0.15f) * cosf(a), (R - 0.15f) * sinf(a) };
    }
    shell[8].a = shell[9].a = 0.0f;

    Collider dome = MakeLathe({ px, 0, pz }, shell, 18);
    dome.yaw = 180.0f;       // äÝÓ ÏæÑÇä ÇáÈíÊ Ýí draw()
    dome.pivotZ = -R;        // äÝÓ ãÝÕáÉ ÇáÞÈÉ Ýí draw()
    dome.tilt = angle;      // äÝÓ ÒÇæíÉ ÝÊÍ ÇáÞÈÉ Ýí draw()
    out.push_back(dome);

    // ÇáÃËÇË íÈÞì ßãÇ åæ
    auto box = [&](float lx, float lz, float w, float d)
        {
            out.push_back(MakeBox({ px - lx, -0.5f, pz - lz }, 180, w, 4.0f, d));
        };
    box(-1.5f, 0.0f, 0.9f, 1.55f);                        // bed
    box(0.6f, -0.1f, 1.0f, 0.65f);                        // table
    box(0.6f, 0.8f, 0.5f, 0.5f);                          // chair
    box(1.55f, -0.1f, 0.5f, 0.5f);                        // chair
    box(0.0f, -1.8f, 1.6f, 0.35f);                        // TV
}


void RockHouse::shadow() const
{
    // ËáÇË äÞÇØ Úáì ãÓÊæì ÇáÙá
    M3DVector3f points[3] = {
        { 0.0f, 1.1, 1.0f},
        { 1.0f, 1.1, 0.0f },
        { 0.0f, 1.1, 0.0f }
    };

    // ÇÊÌÇå ÇáÔãÓ äÝÓå ÇáãÓÊÎÏã Ýí Environment
    GLfloat sunDirection[4] = { 0.3f, 1.0f, 0.5f, 0.0f };

    M3DVector4f plane;
    M3DMatrix44f shadowMat;
    m3dGetPlaneEquation(plane, points[0], points[1], points[2]);
    m3dMakePlanarShadowMatrix(shadowMat, plane, sunDirection);

    const GLfloat black[] = { 0.0f, 0.0f, 0.0f, 0.45f };      // 0.45 ÔÝÇÝíÉ ÇáÙá
    const GLfloat shade[] = { 0.0f, 0.05f, 0.12f, 1.0f };     // áæä ÇáÙá

    glPushAttrib(GL_ALL_ATTRIB_BITS);

    // äÊÌÇåá glColor ÏÇÎá ÊæÇÈÚ ÇáÑÓã æäÓÊÎÏã ãÇÏÉ ÏÇßäÉ
    glEnable(GL_LIGHTING);
    glDisable(GL_COLOR_MATERIAL);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, black);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, shade);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    //glDepthFunc(GL_LESS);          // íãäÚ ÊÑÇßã ÇáÓæÇÏ ÚäÏ ÊÏÇÎá ÇáæÌæå

    glPushMatrix();
    glMultMatrixf((GLfloat*)shadowMat);
    glScalef(0.3, DEPTH / R, 0.3);
    halfSphere(false);
    glPopMatrix();

    glPopAttrib();
}