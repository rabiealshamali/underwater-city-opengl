
#include <windows.h>
#include <GL/gl.h>

#include <iostream>

#include "../include/SpongeBobHouse.h"
#include <cmath>

// ======================================
// Constructor
// ======================================

SpongeBobHouse::SpongeBobHouse(float x , float y)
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
    houseScale = 1.2f;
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


    std::cout << "SpongeBob House models loading requested."
              << std::endl;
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

void SpongeBobHouse::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(houseX, houseY, houseZ);
    glScalef(houseScale, houseScale, houseScale);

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

    glPopMatrix();
    glPopClientAttrib();
    glPopAttrib();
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


bool SpongeBobHouse::isBlocked(float x, float y, float z) const
{
    float lx = (x - houseX) / houseScale;
    float ly = (y - houseY) / houseScale;
    float lz = (z - houseZ) / houseScale;
    float d = sqrtf(lx * lx + lz * lz);

    if (ly >= 5.8f) return false;                  // ›Êﬁ «·”ÿÕ
    if (ly < 1.9f)   // «·√À«À
    {
        if (lx > -1.27f && lx < -0.45f && lz > -1.05f && lz < 0.3f) return true;   // «· Œ 
        if (lx > 0.65f && lx < 1.25f && lz > -1.0f && lz < 0.3f) return true;      // «·ﬂ‰»…
        if (lx > -0.4f && lx < 0.65f && lz > -1.35f && lz < -0.6f) return true;    // «·ÿ«Ê·… Ê«·„’»«Õ
    }
    if (d <= 1.7f && ly <= 5.15f) return false;    // œ«Œ· «·„‰“·
    if (d >= 2.45f) return false;                  // Œ«—Ã «·„‰“·
    if (doorAngle > 70.0f && fabsf(lx) < 0.45f && lz > 0 && ly <= 2.55f)
        return false;                              // › Õ… «·»«»
    return true;                                   // Ãœ«—    
}


float SpongeBobHouse::distanceToDoor(float x, float z) const
{
    float dx = x - houseX, dz = z - (houseZ + 2.15f * houseScale);
    return sqrtf(dx * dx + dz * dz);
}

void SpongeBobHouse::interact(float x, float y, float z)
{
    float dx = x - houseX, dz = z - houseZ;
    float d = sqrtf(dx * dx + dz * dz);

    // ·«  €·ﬁ «·»«» Ê«·ﬂ«„Ì—« Ê«ﬁ›… ›Ì › Õ Â
    if (isDoorOpen && d > 1.7f * houseScale && d < 2.45f * houseScale
        && y <= houseY + 2.55f * houseScale) return;

    setPlayerNear(true);
    toggleDoor();
}
