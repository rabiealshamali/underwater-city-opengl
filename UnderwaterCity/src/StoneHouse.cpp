#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include "../include/StoneHouse.h"
#include "../include/math3d.h"

static const float EYE = 1.4f;        // camera height above the floor
static const float DEG = 57.29578f;

// house size: change these two only (collision, stairs and door follow)
static const float Scale = 2.0f;        // overall scale
static const float SW = 0.75 *Scale;         // width
static const float SH = 1.15f* Scale;         // height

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

static void placeShadow(
    const Model_3DS& m,
    float x,
    float y,
    float z,
    float angle
)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glRotatef(
        angle,
        0.0f, 1.0f, 0.0f
    );

    const_cast<Model_3DS&>(m).DrawShadow();

    glPopMatrix();
}

void StoneHouse::draw() const
{
    light.begin(px, pz, 3.2f * SW, 0.15f, 6.0f * SH);                    // �����

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(px, 0, pz);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);   // door faces the road
    glScalef(SW, SH, SW);

    light.spot(GL_LIGHT1, 0, 5.7f, -0.5f, 0, -0.8f, -0.6f, 55, 0.7f, 0.85f, 1.0f);
    light.point(GL_LIGHT2, 1.8f, 1.4f, 1.2f, 1.0f, 0.75f, 0.4f);

    glPushMatrix(); house.Draw(); glPopMatrix();

    glPushMatrix();                                   // door opens inwards
    glTranslatef(-0.7f, 0, 3.18f);
    glRotatef(doorAngle, 0, 1, 0);
    door.Draw();
    glPopMatrix();

    place(sofa, -2.1f, 0.0f, 0.0f, 90, 1.4f);
    woodTex.Use();
    codeTable.draw(0.0f, 0.0f, -0.9f, 0);
    codeChair.draw(0.9f, 0.0f, -0.9f, -90);
    place(bed, -0.9f, 3.0f, 1.7f, 90, 1.4f);
    light.bulb(0.3f, 2.76f, 1.2f, 0.10f, 0.65f);    // الضوء بالاسفل
    light.bulb(0.4f, 6.0f, 0.1f, 0.29f, 0.65f);   // الضوء الاعلى


    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0, 0.1, 0);

    for (int i = 0; i <= 60.0f; i++)
    {
        float angle = SW*2 * 3.14159265f * i / 30.0f;

        glVertex3f(
            SW*2 * cosf(angle),
            0.1f,
            SW*2 * sinf(angle)
        );
    }

    glEnd();

    glPopMatrix();
    glPopClientAttrib();
    glPopAttrib();

    light.end();   
    shadow();
}
void StoneHouse::drawTransparent() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    glTranslatef(px, 0, pz);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);   // door faces the road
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

bool StoneHouse::ground(float x, float y, float z, float& outY) const
{
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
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
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
    float dx = x - px, dz = z - (pz + 3.2f * SW);
    return sqrtf(dx * dx + dz * dz);
}

void StoneHouse::interact(float x, float y, float z)
{
    x = 2 * px - x;  z = 2 * pz - z;   // rotated 180
    float lx = (x - px) / SW, lz = (z - pz) / SW;
    if (open && fabsf(lx) < 0.8f && lz > 2.7f && lz < 3.5f && y < 2.4f * SH) return;
    open = !open;
}

// ======================================
// Collision (the house is turned 180 degrees)
// ======================================
void StoneHouse::getColliders(std::vector<Collider>& out) const
{
    const float RAD = 3.14159265f / 180.0f;
    // box given in local house coordinates: center, turn, size, bottom and top (world y)
    auto box = [&](float lx, float lz, float yaw, float w, float d, float y0, float y1)
    {
        Vec3 c = { px - lx * SW, (y0 + y1) / 2, pz - lz * SW };
        out.push_back(MakeBox(c, yaw + 180, w * SW, y1 - y0, d * SW));
    };
    auto arc = [&](float a, float r, float w, float d, float y0, float y1)
    {
        box(r * sinf(a * RAD), r * cosf(a * RAD), a, w, d, y0, y1);
    };

    for (int i = 0; i < 20; i++)                          // wall, door gap at angle 0
        arc(13 + 16.7f * (i + 0.5f), 3.15f, 1.0f, 0.5f, 0, 6.4f * SH);
    box(0, 3.15f, 0, 1.4f, 0.5f, 2.4f * SH, 6.4f * SH);  // above the door
    if (doorAngle < 70) box(0, 3.15f, 0, 1.4f, 0.2f, 0, 2.4f * SH);

    for (int i = 0; i < 12; i++)                          // stairs
        arc(106.25f + 12.5f * i, 2.2f, 0.48f, 1.3f, 0, (i + 1) * 0.25f * SH);

    float up = 3.0f * SH;                                 // upper floor height
    for (int i = 0; i < 9; i++)                           // railing
        arc(107 + 14.0f * i, 1.75f, 0.45f, 0.1f, up, up + 1.5f);
    box(0, 0, 0, 6, 6, 5.9f * SH, 6.4f * SH);             // roof

    box(-2.1f, 0, 0, 0.6f, 1.7f, 0, 1.5f);                // sofa
    box(0, -0.9f, 0, 1.0f, 0.65f, 0, 1.5f);               // table
    box(0.9f, -0.9f, 0, 0.5f, 0.5f, 0, 1.5f);             // chair
    box(1.8f, 1.2f, 0, 0.35f, 0.35f, 0, 1.5f);            // lamp
    box(-0.9f, 1.7f, 0, 1.5f, 0.9f, up, up + 1.5f);       // bed
    box(2.45f, 0.1f, 0, 0.35f, 0.35f, up, up + 1.5f);     // upper lamp
}

void StoneHouse::shadow() const
{
    // 1. تحديد مستوى الأرض الذي سيستقبل الظل
    M3DVector3f points[3] = {
        { 0.0f, 0.14f, 1.0f },
        { 1.0f, 0.14f, 0.0f },
        { 0.0f, 0.14f, 0.0f }
    };

    // 2. اتجاه أشعة الشمس
    GLfloat sunDirection[4] = {
        0.3f, 1.0f, 0.5f, 0.0f
    };

    // 3. حساب معادلة مستوى الأرض
    M3DVector4f plane;
    M3DMatrix44f shadowMat;

    m3dGetPlaneEquation(
        plane,
        points[0],
        points[1],
        points[2]
    );

    // 4. إنشاء مصفوفة إسقاط الظل
    m3dMakePlanarShadowMatrix(
        shadowMat,
        plane,
        sunDirection
    );

    // 5. إعدادات رسم الظل
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_COLOR_MATERIAL);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);

    glColor4f(0.0f, 0.02f, 0.06f, 0.45f);

    // 6. تطبيق مصفوفة إسقاط الظل
    glPushMatrix();

    glMultMatrixf((GLfloat*)shadowMat);

    // 7. تطبيق موقع المنزل ودورانه ومقياسه
    glPushMatrix();

    glTranslatef(px, SH, pz);

    glRotatef(
        180.0f,
        0.0f, 1.0f, 0.0f
    );

    glScalef(
        Scale,
        Scale,
        Scale
    );

    // 8. رسم أجزاء المنزل لإسقاط ظلالها

    placeShadow(house, 0, 0, 0, 0);



    

    glPopMatrix();

    glPopMatrix();

    // 9. استعادة إعدادات OpenGL
    glPopAttrib();
}