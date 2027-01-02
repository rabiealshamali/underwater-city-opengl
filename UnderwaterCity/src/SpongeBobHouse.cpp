
#include <windows.h>
#include <GL/gl.h>

#include <iostream>

#include "../include/SpongeBobHouse.h"
#include <cmath>
#include "../include/math3d.h"

// ======================================
// Constructor
// ======================================

SpongeBobHouse::SpongeBobHouse(float x, float y)
{
    doorAngle = 0.0f;

    targetDoorAngle = 0.0f;

    doorRotationSpeed = 100.0f;

    isDoorOpen = false;

    isPlayerNear = false;


    // Door pivot
    doorPivotX = -0.54f;
    doorPivotY = 0.26f;
    doorPivotZ = 2.06f;


    // House position
    houseScale = 2.2f;
    houseY = -0.35f * houseScale;
    houseX = x;
    houseZ = y;
}


// ======================================
// Load Models
// ======================================

void SpongeBobHouse::init()
{
    char bodyPath[] =
        "models/spongebob_house/house_body.3ds";

    char roofPath[] =
        "models/spongebob_house/roof_crown.3ds";

    char doorPath[] =
        "models/spongebob_house/front_door.3ds";

    char framePath[] =
        "models/spongebob_house/window_frame.3ds";

    char glassPath[] =
        "models/spongebob_house/window_glass.3ds";


    houseBody.Load(bodyPath);

    roofCrown.Load(roofPath);

    frontDoor.Load(doorPath);

    windowFrame.Load(framePath);

    windowGlass.Load(glassPath);

    char bedPath[] = "models/spongebob_house/bed.3ds";
    char sofaPath[] = "models/spongebob_house/sofa.3ds";
    char tablePath[] = "models/spongebob_house/table.3ds";
    char lampPath[] = "models/spongebob_house/lamp.3ds";
    bed.Load(bedPath);
    sofa.Load(sofaPath);
    table.Load(tablePath);
    lamp.Load(lampPath);
}


// ======================================
// Update
// ======================================

void SpongeBobHouse::update(float dt)
{
    float difference = targetDoorAngle - doorAngle;

    float movement = doorRotationSpeed * dt;


    if (difference > 0.0f)
    {
        if (difference > movement)
            doorAngle += movement;
        else
            doorAngle = targetDoorAngle;
    }

    else if (difference < 0.0f)
    {
        if (-difference > movement)
            doorAngle -= movement;
        else
            doorAngle = targetDoorAngle;
    }
}


// ======================================
// Draw
// ======================================

static void place(const Model_3DS& m, float x, float y, float z, float angle)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(angle, 0.0f, 1.0f, 0.0f);
    const_cast<Model_3DS&>(m).Draw();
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

void SpongeBobHouse::draw() const
{
    light.begin(houseX, houseZ, 2.2f * houseScale, 0.15f, 5.4f * houseScale);    //(1)   √Ê·«:ÌÃ» „⁄—›… ”»» «·÷—» 

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(houseX, houseY, houseZ);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);   // door faces the road
    glScalef(houseScale, houseScale, houseScale);

    light.point(GL_LIGHT1, 0.5f, 1.25f, -1.15f, 1.0f, 0.8f, 0.45f);   // (2)

    place(houseBody, 0, 0, 0, 0);
    place(roofCrown, 0, 0.0f, 0, 0);

    // Door (rotates around its hinge)
    glPushMatrix();
    glTranslatef(doorPivotX, doorPivotY, doorPivotZ);
    glRotatef(doorAngle, 0.0f, 1.0f, 0.0f);
    place(frontDoor, -doorPivotX, 0, 0.09f, 0);
    glPopMatrix();

    // Two windows
    for (int side = -1; side <= 1; side += 2)
    {
        glPushMatrix();
        glRotatef(50.0f * side, 0.0f, 1.0f, 0.0f);
        place(windowFrame, 0, 3.2f, 2.14f, 0);
        glPopMatrix();
    }

    // Furniture (floor height = 0.36)
    place(bed, -0.85f, 0.36f, -0.35f, 0);
    place(sofa, 0.95f, 0.36f, -0.35f, -90);
    place(table, 0.0f, 0.36f, -0.90f, 0);
    place(lamp, 0.50f, 0.36f, -1.15f, 0);

    light.bulb(0.5f, 1.2f, -1.15f, 0.2f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0, 0.42, 0);

    for (int i = 0; i <= 60.0f; i++)
    {
        float angle = 1.5f * 3.14159265f * i / 30.0f;

        glVertex3f(
            1.5f * cosf(angle),
            0.42f,
            1.5f * sinf(angle)
        );
    }

    glEnd();

    glPopMatrix();
    glPopClientAttrib();
    glPopAttrib();

    light.end();                                        // (3) √ŒÌ—«
	shadow();
}
void SpongeBobHouse::drawTransparent() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(1.0f, 1.0f, 1.0f, 0.45f);

    glPushMatrix();
    glTranslatef(houseX, houseY, houseZ);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);   // door faces the road
    glScalef(houseScale, houseScale, houseScale);
    for (int side = -1; side <= 1; side += 2)
    {
        glPushMatrix();
        glRotatef(50.0f * side, 0.0f, 1.0f, 0.0f);
        place(windowGlass, 0, 3.2f, 2.17f, 0);
        glPopMatrix();
    }
    glPopMatrix();

    glPopClientAttrib();
    glPopAttrib();
}


// ======================================
// Player Proximity
// ======================================

void SpongeBobHouse::setPlayerNear(bool isNear)
{
    isPlayerNear = isNear;
}


// ======================================
// Toggle Door
// ======================================

void SpongeBobHouse::toggleDoor()
{
    if (!isPlayerNear)
        return;


    if (isDoorOpen)
    {
        targetDoorAngle = 0.0f;

        isDoorOpen = false;
    }

    else
    {
        targetDoorAngle = 90.0f;

        isDoorOpen = true;
    }
}


// ======================================
// Get Door State
// ======================================

bool SpongeBobHouse::getDoorState() const
{
    return isDoorOpen;
}


float SpongeBobHouse::distanceToDoor(float x, float z) const
{
    x = 2 * houseX - x;  z = 2 * houseZ - z;   // rotated 180
    float dx = x - houseX, dz = z - (houseZ + 2.15f * houseScale);
    return sqrtf(dx * dx + dz * dz);
}

void SpongeBobHouse::interact(float x, float y, float z)
{
    x = 2 * houseX - x;  z = 2 * houseZ - z;   // rotated 180
    float dx = x - houseX, dz = z - houseZ;
    float d = sqrtf(dx * dx + dz * dz);

    // ·«  €·ﬁ «·»«» Ê«·ﬂ«„Ì—« Ê«ﬁ›… ›Ì › Õ Â
    if (isDoorOpen && d > 1.7f * houseScale && d < 2.45f * houseScale
        && y <= houseY + 2.55f * houseScale) return;

    setPlayerNear(true);
    toggleDoor();
}

// ======================================
// Collision (the house is turned 180 degrees)
// ======================================
void SpongeBobHouse::getColliders(std::vector<Collider>& out) const
{
    const float RAD = 3.14159265f / 180.0f;
    const float k = houseScale;
    auto box = [&](float lx, float lz, float yaw, float w, float d, float y0, float y1)
    {
        Vec3 c = { houseX - lx * k, (y0 + y1) / 2, houseZ - lz * k };
        out.push_back(MakeBox(c, yaw + 180, w * k, y1 - y0, d * k));
    };
    float top = houseY + 5.8f * k, door = houseY + 2.55f * k;

    for (int i = 0; i < 18; i++)                          // wall, door gap at angle 0
    {
        float a = 18 + 18.0f * (i + 0.5f);
        box(2.05f * sinf(a * RAD), 2.05f * cosf(a * RAD), a, 0.68f, 0.6f, 0, top);
    }
    box(0, 2.05f, 0, 1.3f, 0.6f, door, top);              // above the door
    if (doorAngle < 70) box(0, 2.1f, 0, 1.3f, 0.2f, 0, door);
    box(0, 0, 0, 4, 4, houseY + 5.4f * k, top);           // roof

    box(-0.86f, -0.37f, 0, 0.75f, 1.25f, 0, 1.5f);        // bed
    box(0.95f, -0.35f, 0, 0.5f, 1.2f, 0, 1.5f);           // sofa
    box(0.1f, -0.97f, 0, 1.0f, 0.65f, 0, 1.5f);           // table and lamp
}


void SpongeBobHouse::shadow() const
{
    // 1.  ÕœÌœ „” ÊÏ «·√—÷ «·–Ì ”Ì” ﬁ»· «·Ÿ·
    M3DVector3f points[3] = {
        { 0.0f, 0.14f, 1.0f },
        { 1.0f, 0.14f, 0.0f },
        { 0.0f, 0.14f, 0.0f }
    };

    // 2. « Ã«Â √‘⁄… «·‘„”
    GLfloat sunDirection[4] = {
        0.3f, 1.0f, 0.5f, 0.0f
    };

    // 3. Õ”«» „⁄«œ·… „” ÊÏ «·√—÷
    M3DVector4f plane;
    M3DMatrix44f shadowMat;

    m3dGetPlaneEquation(
        plane,
        points[0],
        points[1],
        points[2]
    );

    // 4. ≈‰‘«¡ „’›Ê›… ≈”ﬁ«ÿ «·Ÿ·
    m3dMakePlanarShadowMatrix(
        shadowMat,
        plane,
        sunDirection
    );

    // 5. ≈⁄œ«œ«  —”„ «·Ÿ·
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_COLOR_MATERIAL);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);

    glColor4f(0.0f, 0.02f, 0.06f, 0.45f);

    // 6.  ÿ»Ìﬁ „’›Ê›… ≈”ﬁ«ÿ «·Ÿ·
    glPushMatrix();

    glMultMatrixf((GLfloat*)shadowMat);

    // 7.  ÿ»Ìﬁ „Êﬁ⁄ «·„‰“· ÊœÊ—«‰Â Ê„ﬁÌ«”Â
    glPushMatrix();

    glTranslatef(houseX, houseY, houseZ);

    glRotatef(
        180.0f,
        0.0f, 1.0f, 0.0f
    );

    glScalef(
        houseScale,
        houseScale,
        houseScale
    );

    // 8. —”„ √Ã“«¡ «·„‰“· ·≈”ﬁ«ÿ Ÿ·«·Â«

    placeShadow(houseBody, 0, 0, 0, 0);

    placeShadow(roofCrown, 0, 0, 0, 0);

   // // «·»«» «·„ Õ—ﬂ
   // glPushMatrix();

   // glTranslatef(
   //     doorPivotX,
   //     doorPivotY,
   //     doorPivotZ
   // );

   // glRotatef(
   //     doorAngle,
   //     0.0f, 1.0f, 0.0f
   // );

   // place(frontDoor, -doorPivotX, 0, 0.09f, 0);

   // glPopMatrix();

   // // ≈ÿ«—«  «·‰Ê«›–
   ///* for (int side = -1; side <= 1; side += 2)
   // {
   //     glPushMatrix();

   //     glRotatef(
   //         50.0f * side,
   //         0.0f, 1.0f, 0.0f
   //     );

   //     place(windowFrame, 0, 3.2f, 2.14f, 0);

   //     glPopMatrix();
   // }*/

   // //// «·√À«À «·œ«Œ·Ì
   // //place(bed, -0.85f, 0.36f, -0.35f, 0);

   // //place(sofa, 0.95f, 0.36f, -0.35f, -90);

   // //place(table, 0.0f, 0.36f, -0.90f, 0);

   // //place(lamp, 0.50f, 0.36f, -1.15f, 0);

    glPopMatrix();

    glPopMatrix();

    // 9. «” ⁄«œ… ≈⁄œ«œ«  OpenGL
    glPopAttrib();
}