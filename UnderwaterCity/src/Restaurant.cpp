
#include <windows.h>
#include <gl.h>
#include <cmath>

#include "Restaurant.h"

// =====================================================
// CONFIGURATION
// =====================================================

static const float POS_X = -16.7f;
static const float POS_Z = 18;

static const float MODEL_SCALE = 1.0f;

static const float WIDTH = 16.0f;
static const float DEPTH = 14.0f;
static const float WALL_HEIGHT = 4.5f;

static const float HALF_W = WIDTH * 0.5f;
static const float HALF_D = DEPTH * 0.5f;

static const float FRONT_Z = HALF_D;
static const float BACK_Z = -HALF_D;

static const float PI = 3.14159265f;
static const float TWO_PI = 6.2831853f;


// Front opening
static const float DOOR_HALF = 1.20f;
static const float DOOR_BOTTOM = 0.42f;
static const float DOOR_TOP = 2.75f;

// Glass
static const float GLASS_BOTTOM = 0.42f;
static const float GLASS_TOP = 2.75f;
static const float GLASS_ALPHA = 0.32f;
static const float GLASS_OFFSET = 0.025f;

// =====================================================
// BOX
// =====================================================

static void box(
    float cx, float y, float cz,
    float w, float h, float d,
    float r, float g, float b)
{
    float x1 = cx - w * 0.5f;
    float x2 = cx + w * 0.5f;

    float y1 = y;
    float y2 = y + h;

    float z1 = cz - d * 0.5f;
    float z2 = cz + d * 0.5f;

    glColor3f(r, g, b);

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);
    glVertex3f(x1, y1, z2);
    glVertex3f(x2, y1, z2);
    glVertex3f(x2, y2, z2);
    glVertex3f(x1, y2, z2);

    glNormal3f(0, 0, -1);
    glVertex3f(x2, y1, z1);
    glVertex3f(x1, y1, z1);
    glVertex3f(x1, y2, z1);
    glVertex3f(x2, y2, z1);

    glNormal3f(-1, 0, 0);
    glVertex3f(x1, y1, z1);
    glVertex3f(x1, y1, z2);
    glVertex3f(x1, y2, z2);
    glVertex3f(x1, y2, z1);

    glNormal3f(1, 0, 0);
    glVertex3f(x2, y1, z2);
    glVertex3f(x2, y1, z1);
    glVertex3f(x2, y2, z1);
    glVertex3f(x2, y2, z2);

    glNormal3f(0, 1, 0);
    glVertex3f(x1, y2, z1);
    glVertex3f(x1, y2, z2);
    glVertex3f(x2, y2, z2);
    glVertex3f(x2, y2, z1);

    glNormal3f(0, -1, 0);
    glVertex3f(x1, y1, z2);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y1, z1);
    glVertex3f(x2, y1, z2);

    glEnd();
}

// =====================================================
// WOOD
// =====================================================

static void plank(
    float x, float y, float z,
    float w, float h, float d,
    int variation)
{
    const float colors[5][3] =
    {
        {0.48f, 0.30f, 0.15f},
        {0.40f, 0.24f, 0.11f},
        {0.54f, 0.35f, 0.19f},
        {0.44f, 0.27f, 0.12f},
        {0.50f, 0.31f, 0.16f}
    };

    variation = variation % 5;

    box(
        x, y, z,
        w, h, d,
        colors[variation][0],
        colors[variation][1],
        colors[variation][2]
    );
}


// =====================================================
// RESTAURANT LIGHT SOURCES
// =====================================================

static void setupRestaurantLighting()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);

    glColorMaterial(
        GL_FRONT_AND_BACK,
        GL_AMBIENT_AND_DIFFUSE
    );

    GLfloat ambient[] = { 0.15f, 0.12f, 0.09f, 1.0f };
    GLfloat specular[] = { 0.3f, 0.25f, 0.2f, 1.0f };

    GLfloat diningColor[] = { 1.0f, 0.72f, 0.40f, 1.0f };
    GLfloat kitchenColor[] = { 0.85f, 0.90f, 1.0f, 1.0f };

    GLfloat lightPositions[3][4] =
    {
        { -3.0f, 3.60f, 2.4f, 1.0f },
        {  3.0f, 3.60f, 2.4f, 1.0f },
        {  5.8f, 3.60f, -5.3f, 1.0f }
    };

    for (int i = 0; i < 3; i++)
    {
        GLenum light = GL_LIGHT1 + i;

        glLightfv(light, GL_POSITION, lightPositions[i]);
        glLightfv(light, GL_AMBIENT, ambient);
        glLightfv(
            light,
            GL_DIFFUSE,
            i == 2 ? kitchenColor : diningColor
        );
        glLightfv(light, GL_SPECULAR, specular);

        glLightf(light, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(light, GL_LINEAR_ATTENUATION, 0.025f);
        glLightf(light, GL_QUADRATIC_ATTENUATION, 0.001f);

        glEnable(light);
    }
}


static void drawVisibleLamp(float x, float z)
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_LINE_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    glPushMatrix();

    glTranslatef(x, 4.25f, z);

    // Hanging wire
    box(
        0, 0.10f, 0,
        0.04f, 0.28f, 0.04f,
        0.12f, 0.08f, 0.04f
    );

    // Lamp shade
    glColor3f(0.24f, 0.14f, 0.065f);

    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= 32; i++)
    {
        float a = TWO_PI * i / 32.0f;

        glVertex3f(
            0.10f * cosf(a), 0.0f,
            0.10f * sinf(a)
        );

        glVertex3f(
            0.38f * cosf(a), -0.34f,
            0.38f * sinf(a)
        );
    }

    glEnd();

    // Golden rim
    glColor3f(0.95f, 0.62f, 0.20f);
    glLineWidth(3.0f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 32; i++)
    {
        float a = TWO_PI * i / 32.0f;

        glVertex3f(
            0.38f * cosf(a),
            -0.34f,
            0.38f * sinf(a)
        );
    }

    glEnd();

    // Bright bulb
    glColor3f(1.0f, 0.85f, 0.30f);

    glPushMatrix();

    glTranslatef(0, -0.45f, 0);

    const int segments = 20;
    const int rings = 10;
    const float radius = 0.13f;

    for (int j = 0; j < rings; j++)
    {
        float lat0 = -PI * 0.5f + PI * j / rings;
        float lat1 = -PI * 0.5f + PI * (j + 1) / rings;

        glBegin(GL_QUAD_STRIP);

        for (int i = 0; i <= segments; i++)
        {
            float a = TWO_PI * i / segments;

            glVertex3f(
                radius * cosf(lat0) * cosf(a),
                radius * sinf(lat0),
                radius * cosf(lat0) * sinf(a)
            );

            glVertex3f(
                radius * cosf(lat1) * cosf(a),
                radius * sinf(lat1),
                radius * cosf(lat1) * sinf(a)
            );
        }

        glEnd();
    }

    glPopMatrix();

    glPopMatrix();

    glPopAttrib();
}




// =====================================================
// RESTAURANT LAMPS
// =====================================================

static void drawRestaurantLamps()
{
    drawVisibleLamp(-3.0f, 2.4f);
    drawVisibleLamp(3.0f, 2.4f);
    drawVisibleLamp(5.8f, -5.3f);
}




// =====================================================
// ROUND WOODEN TABLE
// =====================================================

static void drawRoundTable()
{
    const float radius = 0.85f;
    const float bottomY = 1.23f;
    const float topY = 1.35f;
    const int segments = 12;

    // Four legs
    for (int x = -1; x <= 1; x += 2)
    {
        for (int z = -1; z <= 1; z += 2)
        {
            box(
                x * 0.35f, 0.42f, z * 0.35f,
                0.14f, 0.81f, 0.14f,
                0.38f, 0.23f, 0.12f
            );
        }
    }

    // Tabletop sides
    glColor3f(0.40f, 0.24f, 0.11f);

    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= segments; i++)
    {
        float a = TWO_PI * i / segments;

        float x = cosf(a) * radius;
        float z = sinf(a) * radius;

        glNormal3f(cosf(a), 0, sinf(a));

        glVertex3f(x, bottomY, z);
        glVertex3f(x, topY, z);
    }

    glEnd();

    // Top surface
    glColor3f(0.52f, 0.33f, 0.17f);

    glBegin(GL_TRIANGLE_FAN);

    glNormal3f(0, 1, 0);
    glVertex3f(0, topY, 0);

    for (int i = 0; i <= segments; i++)
    {
        float a = TWO_PI * i / segments;

        glVertex3f(
            cosf(a) * radius,
            topY,
            sinf(a) * radius
        );
    }

    glEnd();
}

// =====================================================
// FRONT NAIL
// =====================================================

// =====================================================
// CLASSIC WOODEN CHAIR
// Facing local positive Z
// =====================================================

static void drawClassicChair()
{
    // Four legs
    for (int x = -1; x <= 1; x += 2)
    {
        for (int z = -1; z <= 1; z += 2)
        {
            box(
                x * 0.23f, 0.42f, z * 0.23f,
                0.10f, 0.43f, 0.10f,
                0.38f, 0.23f, 0.12f
            );
        }
    }

    // Seat
    box(
        0, 0.85f, 0,
        0.60f, 0.12f, 0.60f,
        0.52f, 0.33f, 0.17f
    );

    // Backrest
    box(
        0, 0.98f, -0.25f,
        0.60f, 0.65f, 0.10f,
        0.38f, 0.23f, 0.12f
    );
}





// =====================================================
// ALL RESTAURANT LAMPS
// =====================================================





// =====================================================
// FOOD DISKS
// =====================================================

static void drawFoodDisk(
    float y,
    float radius,
    float height,
    float r, float g, float b)
{
    const int segments = 24;

    // Side
    glColor3f(r * 0.78f, g * 0.78f, b * 0.78f);

    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= segments; i++)
    {
        float a = TWO_PI * i / segments;

        float x = cosf(a) * radius;
        float z = sinf(a) * radius;

        glNormal3f(cosf(a), 0, sinf(a));

        glVertex3f(x, y, z);
        glVertex3f(x, y + height, z);
    }

    glEnd();

    // Top
    glColor3f(r, g, b);

    glBegin(GL_TRIANGLE_FAN);

    glNormal3f(0, 1, 0);
    glVertex3f(0, y + height, 0);

    for (int i = 0; i <= segments; i++)
    {
        float a = TWO_PI * i / segments;

        glVertex3f(
            cosf(a) * radius,
            y + height,
            sinf(a) * radius
        );
    }

    glEnd();
}


// =====================================================
// WHITE PLATE
// =====================================================

static void drawBurgerPlate()
{
    // White plate body
    drawFoodDisk(
        1.365f,
        0.32f,
        0.035f,
        0.88f, 0.88f, 0.84f
    );

    // Raised plate rim
    drawFoodDisk(
        1.395f,
        0.32f,
        0.025f,
        0.98f, 0.98f, 0.95f
    );

    // Inner serving surface
    drawFoodDisk(
        1.420f,
        0.255f,
        0.008f,
        0.95f, 0.95f, 0.91f
    );
}


// =====================================================
// KRABBY PATTY BURGER
// =====================================================

static void drawBurger()
{
    glPushMatrix();

    // Bottom bun
    drawFoodDisk(
        1.43f,
        0.19f,
        0.09f,
        0.75f, 0.38f, 0.12f
    );

    // Beef patty
    drawFoodDisk(
        1.51f,
        0.195f,
        0.075f,
        0.30f, 0.12f, 0.045f
    );

    // Cheese
    drawFoodDisk(
        1.575f,
        0.205f,
        0.035f,
        1.0f, 0.75f, 0.08f
    );

    // Lettuce
    drawFoodDisk(
        1.605f,
        0.20f,
        0.035f,
        0.15f, 0.65f, 0.12f
    );

    // Tomato
    drawFoodDisk(
        1.635f,
        0.18f,
        0.035f,
        0.85f, 0.12f, 0.08f
    );

    // Top bun
    drawFoodDisk(
        1.665f,
        0.19f,
        0.105f,
        0.85f, 0.48f, 0.16f
    );

    // Sesame seeds
    glColor3f(1.0f, 0.88f, 0.55f);

    for (int i = 0; i < 9; i++)
    {
        float a = TWO_PI * i / 9.0f;

        float x = cosf(a) * 0.11f;
        float z = sinf(a) * 0.11f;

        box(
            x,
            1.775f,
            z,
            0.025f,
            0.008f,
            0.012f,
            1.0f, 0.88f, 0.55f
        );
    }

    box(
        0, 1.775f, 0,
        0.025f, 0.008f, 0.012f,
        1.0f, 0.88f, 0.55f
    );

    glPopMatrix();
}


// =====================================================
// BURGER WITH PLATE
// =====================================================

static void drawBurgerMeal()
{
    glPushMatrix();

    drawBurgerPlate();
    drawBurger();

    glPopMatrix();
}

// =====================================================
// TABLE WITH tow CHAIRS
// =====================================================

static void drawDiningSet(float x, float z)
{
    glPushMatrix();

    glTranslatef(x, 0, z);

    // Table

    drawRoundTable();
    // Burger meal for front chair
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.48f);
    drawBurgerMeal();
    glPopMatrix();

    // Burger meal for back chair
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.48f);
    drawBurgerMeal();
    glPopMatrix();
    // Front chair

    glPushMatrix();
    glTranslatef(0, 0, 1.30f);
    glRotatef(180, 0, 1, 0);
    drawClassicChair();
    glPopMatrix();

    // Back chair

    glPushMatrix();
    glTranslatef(0, 0, -1.30f);
    drawClassicChair();
    glPopMatrix();

    
    glPopMatrix();
}

// =====================================================
// KRABBY PATTY GRIDDLE
// =====================================================

static void drawGriddle()
{
    // Main metal body
    box(
        5.8f, 0.30f, -5.3f,
        1.8f, 0.9f, 1.2f,
        0.30f, 0.31f, 0.33f
    );

    // Flat cooking surface
    box(
        5.8f, 1.20f, -5.3f,
        1.9f, 0.12f, 1.3f,
        0.55f, 0.56f, 0.58f
    );

    // Front control panel
    box(
        5.8f, 0.65f, -4.67f,
        1.5f, 0.3f, 0.08f,
        0.18f, 0.19f, 0.21f
    );

    // Control knobs
    for (int i = 0; i < 3; i++)
    {
        box(
            5.3f + i * 0.5f,
            0.75f,
            -4.61f,
            0.12f, 0.12f, 0.06f,
            0.75f, 0.72f, 0.65f
        );
    }
}

// =====================================================
// KITCHEN PREPARATION TABLE
// =====================================================

static void drawKitchenTable()
{
    // Four legs
    for (int x = -1; x <= 1; x += 2)
    {
        for (int z = -1; z <= 1; z += 2)
        {
            box(
                3.4f + x * 0.7f,
                0.30f,
                -5.3f + z * 0.3f,
                0.12f, 0.9f, 0.12f,
                0.32f, 0.33f, 0.35f
            );
        }
    }

    // Metal tabletop
    box(
        3.4f, 1.20f, -5.3f,
        1.7f, 0.12f, 0.9f,
        0.65f, 0.66f, 0.68f
    );

    // Ingredient containers

    // Lettuce
    box(
        2.9f, 1.32f, -5.3f,
        0.35f, 0.12f, 0.35f,
        0.20f, 0.65f, 0.20f
    );

    // Tomato
    box(
        3.4f, 1.32f, -5.3f,
        0.35f, 0.12f, 0.35f,
        0.85f, 0.20f, 0.12f
    );

    // Cheese
    box(
        3.9f, 1.32f, -5.3f,
        0.35f, 0.12f, 0.35f,
        0.95f, 0.75f, 0.15f
    );
}

// =====================================================
// MANUAL KRUSTY KRAB CASHIER BOAT
// =====================================================

static void drawBoatPorthole(float side, float z)
{
    const float x = side * 0.70f;
    const float y = 0.83f;

    // Dark outer rim
    glColor3f(0.16f, 0.10f, 0.055f);
    glBegin(GL_TRIANGLE_FAN);

    glNormal3f(side, 0, 0);
    glVertex3f(x, y, z);

    for (int i = 0; i <= 24; i++)
    {
        float a = TWO_PI * i / 24.0f;

        glVertex3f(
            x,
            y + cosf(a) * 0.15f,
            z + sinf(a) * 0.15f
        );
    }

    glEnd();

    // Golden ring
    glColor3f(0.85f, 0.58f, 0.20f);

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x + side * 0.012f, y, z);

    for (int i = 0; i <= 24; i++)
    {
        float a = TWO_PI * i / 24.0f;

        glVertex3f(
            x + side * 0.012f,
            y + cosf(a) * 0.115f,
            z + sinf(a) * 0.115f
        );
    }

    glEnd();

    // Blue glass
    glColor3f(0.12f, 0.48f, 0.62f);

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x + side * 0.025f, y, z);

    for (int i = 0; i <= 24; i++)
    {
        float a = TWO_PI * i / 24.0f;

        glVertex3f(
            x + side * 0.025f,
            y + cosf(a) * 0.085f,
            z + sinf(a) * 0.085f
        );
    }

    glEnd();
}


// =====================================================
// BOAT HULL
// =====================================================

static void drawCashierBoat()
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_LIGHTING_BIT |
        GL_LINE_BIT
    );

    glDisable(GL_TEXTURE_2D);

    glPushMatrix();

    // Position next to the kitchen
    glTranslatef(-0.8f, 0.084f, -4.80f);

    // Boat dimensions
    glScalef(0.80f, 0.80f, 0.80f);

    const int N = 7;

    const float z[N] =
    {
        -1.60f, -1.30f, -0.80f,
         0.00f,
         0.80f, 1.30f, 1.60f
    };

    const float bottomWidth[N] =
    {
        0.02f, 0.22f, 0.38f,
        0.42f,
        0.38f, 0.22f, 0.02f
    };

    const float topWidth[N] =
    {
        0.05f, 0.42f, 0.72f,
        0.82f,
        0.72f, 0.42f, 0.05f
    };

    const float bottomY = 0.47f;
    const float topY = 1.20f;

    const float wood[4][3] =
    {
        {0.30f, 0.16f, 0.075f},
        {0.43f, 0.25f, 0.11f},
        {0.53f, 0.33f, 0.16f},
        {0.38f, 0.21f, 0.09f}
    };

    // ---------------------------------------------
    // Bottom of hull
    // ---------------------------------------------

    glBegin(GL_QUADS);

    glNormal3f(0, -1, 0);

    for (int i = 0; i < N - 1; i++)
    {
        glColor3f(0.27f, 0.14f, 0.065f);

        glVertex3f(-bottomWidth[i], bottomY, z[i]);
        glVertex3f(bottomWidth[i], bottomY, z[i]);

        glVertex3f(
            bottomWidth[i + 1],
            bottomY,
            z[i + 1]
        );

        glVertex3f(
            -bottomWidth[i + 1],
            bottomY,
            z[i + 1]
        );
    }

    glEnd();


    // ---------------------------------------------
    // Wooden sides - horizontal plank layers
    // ---------------------------------------------

    for (int side = -1; side <= 1; side += 2)
    {
        for (int row = 0; row < 4; row++)
        {
            float t0 = row / 4.0f;
            float t1 = (row + 1) / 4.0f;

            float y0 = bottomY + (topY - bottomY) * t0;
            float y1 = bottomY + (topY - bottomY) * t1;

            glBegin(GL_QUADS);

            for (int i = 0; i < N - 1; i++)
            {
                float w00 =
                    bottomWidth[i] +
                    (topWidth[i] - bottomWidth[i]) * t0;

                float w01 =
                    bottomWidth[i + 1] +
                    (topWidth[i + 1] - bottomWidth[i + 1]) * t0;

                float w10 =
                    bottomWidth[i] +
                    (topWidth[i] - bottomWidth[i]) * t1;

                float w11 =
                    bottomWidth[i + 1] +
                    (topWidth[i + 1] - bottomWidth[i + 1]) * t1;

                int colorIndex = (i + row) % 4;

                glColor3f(
                    wood[colorIndex][0],
                    wood[colorIndex][1],
                    wood[colorIndex][2]
                );

                glNormal3f(side * 0.8f, 0.5f, 0);

                glVertex3f(side * w00, y0, z[i]);
                glVertex3f(side * w01, y0, z[i + 1]);
                glVertex3f(side * w11, y1, z[i + 1]);
                glVertex3f(side * w10, y1, z[i]);
            }

            glEnd();
        }
    }


    // ---------------------------------------------
    // Upper wooden rails
    // ---------------------------------------------

    for (int side = -1; side <= 1; side += 2)
    {
        for (int i = 0; i < N - 1; i++)
        {
            float averageWidth =
                (topWidth[i] + topWidth[i + 1]) * 0.5f;

            float halfRail =
                averageWidth < 0.15f
                ? averageWidth * 0.65f
                : 0.12f;

            float dz = z[i + 1] - z[i];

            box(
                side * (averageWidth - halfRail),
                1.17f,
                (z[i] + z[i + 1]) * 0.5f,
                halfRail * 2.0f,
                0.18f,
                dz + 0.025f,
                0.30f, 0.15f, 0.065f
            );
        }
    }


    // ---------------------------------------------
    // Interior wooden deck
    // ---------------------------------------------

    box(
        0, 1.00f, 0,
        1.20f, 0.09f, 2.65f,
        0.48f, 0.29f, 0.13f
    );


    // ---------------------------------------------
    // Bow and stern decorative caps
    // ---------------------------------------------

    box(
        0, 1.17f, -1.42f,
        0.48f, 0.18f, 0.20f,
        0.57f, 0.35f, 0.16f
    );

    box(
        0, 1.17f, 1.42f,
        0.48f, 0.18f, 0.20f,
        0.57f, 0.35f, 0.16f
    );


    // ---------------------------------------------
    // Cashier counter base
    // ---------------------------------------------

    box(
        0, 1.05f, 0,
        1.05f, 0.47f, 0.72f,
        0.35f, 0.19f, 0.085f
    );

    // Front decorative panel
    box(
        0, 1.10f, 0.38f,
        0.90f, 0.32f, 0.09f,
        0.52f, 0.30f, 0.13f
    );

    // Countertop
    box(
        0, 1.52f, 0,
        1.32f, 0.13f, 0.92f,
        0.62f, 0.39f, 0.19f
    );


    // ---------------------------------------------
    // Cash register
    // ---------------------------------------------

    // Register base
    box(
        0, 1.65f, -0.12f,
        0.48f, 0.18f, 0.40f,
        0.22f, 0.23f, 0.24f
    );

    // Screen
    box(
        0, 1.82f, -0.24f,
        0.40f, 0.27f, 0.12f,
        0.045f, 0.07f, 0.08f
    );

    // Screen highlight
    box(
        0, 1.94f, -0.172f,
        0.30f, 0.025f, 0.012f,
        0.18f, 0.65f, 0.78f
    );

    // Cash drawer
    box(
        0, 1.65f, 0.38f,
        0.48f, 0.13f, 0.25f,
        0.28f, 0.29f, 0.30f
    );

    // Drawer handle
    box(
        0, 1.70f, 0.515f,
        0.17f, 0.035f, 0.025f,
        0.80f, 0.65f, 0.30f
    );


    // ---------------------------------------------
    // Portholes
    // ---------------------------------------------

    drawBoatPorthole(-1, -0.65f);
    drawBoatPorthole(-1, 0.65f);

    drawBoatPorthole(1, -0.65f);
    drawBoatPorthole(1, 0.65f);


    // ---------------------------------------------
    // Wood decoration on the bow
    // ---------------------------------------------

    box(
        0, 1.34f, -1.30f,
        0.30f, 0.10f, 0.08f,
        0.75f, 0.48f, 0.20f
    );

    glPopMatrix();

    glPopAttrib();
}

static void drawFrontNail(float x, float y, float z)
{
    const float radius = 0.045f;

    glColor3f(0.18f, 0.20f, 0.21f);

    glBegin(GL_TRIANGLE_FAN);

    glNormal3f(0, 0, 1);

    glVertex3f(x, y, z);

    for (int i = 0; i <= 20; i++)
    {
        float a = TWO_PI * i / 20.0f;

        glVertex3f(
            x + cosf(a) * radius,
            y + sinf(a) * radius,
            z
        );
    }

    glEnd();
}

// =====================================================
// SIDE NAIL
// =====================================================

static void drawSideNail(
    float x, float y, float z,
    bool rightSide)
{
    const float radius = 0.045f;

    float direction = rightSide ? 1.0f : -1.0f;

    glColor3f(0.18f, 0.20f, 0.21f);

    glBegin(GL_TRIANGLE_FAN);

    glNormal3f(direction, 0, 0);

    glVertex3f(x, y, z);

    for (int i = 0; i <= 20; i++)
    {
        float a = TWO_PI * i / 20.0f;

        glVertex3f(
            x,
            y + cosf(a) * radius,
            z + sinf(a) * radius
        );
    }

    glEnd();
}

// =====================================================
// FRONT GLASS
// =====================================================

static void drawGlassPane(
    float x1, float x2,
    float y1, float y2,
    float z)
{
    glColor4f(
        0.35f, 0.78f, 0.90f,
        GLASS_ALPHA
    );

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);

    glVertex3f(x1, y1, z);
    glVertex3f(x2, y1, z);
    glVertex3f(x2, y2, z);
    glVertex3f(x1, y2, z);

    glEnd();
}

// =====================================================
// SIDE GLASS
// =====================================================

static void drawSideGlassPane(
    float x,
    float z1, float z2,
    float y1, float y2,
    bool rightSide)
{
    glColor4f(
        0.35f, 0.78f, 0.90f,
        GLASS_ALPHA
    );

    glBegin(GL_QUADS);

    glNormal3f(rightSide ? 1.0f : -1.0f, 0, 0);

    glVertex3f(x, y1, z1);
    glVertex3f(x, y1, z2);
    glVertex3f(x, y2, z2);
    glVertex3f(x, y2, z1);

    glEnd();
}

// =====================================================
// CONSTRUCTOR
// =====================================================

Restaurant::Restaurant()
    : doorAngle(0.0f),
    doorTargetAngle(0.0f),
    kitchenDoorAngle(0.0f),
    kitchenDoorTargetAngle(0.0f)
{
}



// =====================================================
// DOOR INTERACTION
// =====================================================

bool Restaurant::tryToggleDoor(
    float cameraX,
    float cameraZ,
    float forwardX,
    float forwardZ)
{
    // Door center in world coordinates

    const float doorX = POS_X;

    const float doorZ =
        POS_Z + FRONT_Z * MODEL_SCALE;

    // Direction from camera to door

    float dx = doorX - cameraX;
    float dz = doorZ - cameraZ;

    float distance = sqrtf(dx * dx + dz * dz);

    // Distance restriction

    const float INTERACTION_DISTANCE = 8.0f;

    if (distance > INTERACTION_DISTANCE)
        return false;

    if (distance < 0.001f)
        return false;

    // Normalize direction

    dx /= distance;
    dz /= distance;

    // Check camera direction

    float dot =
        forwardX * dx +
        forwardZ * dz;

    // Must look directly enough at the door

    const float LOOK_THRESHOLD = 0.82f;

    if (dot < LOOK_THRESHOLD)
        return false;

    // Toggle door

    if (doorTargetAngle < 45.0f)
        doorTargetAngle = 90.0f;
    else
        doorTargetAngle = 0.0f;

    return true;
}
// =====================================================
// KITCHEN DOOR INTERACTION
// =====================================================

bool Restaurant::tryToggleKitchenDoor(
    float cameraX,
    float cameraZ,
    float forwardX,
    float forwardZ)
{
    // Kitchen door center in WORLD coordinates

    const float doorX =
        POS_X + (3.8f + 0.95f) * MODEL_SCALE;

    const float doorZ =
        POS_Z + (-2.8f) * MODEL_SCALE;

    float dx = doorX - cameraX;
    float dz = doorZ - cameraZ;

    float distance = sqrtf(dx * dx + dz * dz);

    const float INTERACTION_DISTANCE = 8.0f;

    if (distance > INTERACTION_DISTANCE)
        return false;

    if (distance < 0.001f)
        return false;

    dx /= distance;
    dz /= distance;

    float dot =
        forwardX * dx +
        forwardZ * dz;

    const float LOOK_THRESHOLD = 0.82f;

    if (dot < LOOK_THRESHOLD)
        return false;

    // Toggle kitchen door

    if (kitchenDoorTargetAngle < 45.0f)
        kitchenDoorTargetAngle = 90.0f;
    else
        kitchenDoorTargetAngle = 0.0f;

    return true;
}

// =====================================================
// DOOR ANIMATION
// =====================================================

// =====================================================
// DOOR ANIMATION
// =====================================================

void Restaurant::update(float dt)
{
    const float OPEN_SPEED = 180.0f;

    // ---------------------------------
    // Main restaurant door
    // ---------------------------------

    float difference =
        doorTargetAngle - doorAngle;

    float step = OPEN_SPEED * dt;

    if (fabsf(difference) < step)
    {
        doorAngle = doorTargetAngle;
    }
    else if (difference > 0)
    {
        doorAngle += step;
    }
    else
    {
        doorAngle -= step;
    }

    // ---------------------------------
    // Kitchen door
    // ---------------------------------

    float kitchenDifference =
        kitchenDoorTargetAngle - kitchenDoorAngle;

    if (fabsf(kitchenDifference) < step)
    {
        kitchenDoorAngle = kitchenDoorTargetAngle;
    }
    else if (kitchenDifference > 0)
    {
        kitchenDoorAngle += step;
    }
    else
    {
        kitchenDoorAngle -= step;
    }
}

// =====================================================
// MAIN DRAW
// =====================================================

void Restaurant::draw() const
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_LIGHTING_BIT
    );

    glDisable(GL_TEXTURE_2D);

    glPushMatrix();

    glTranslatef(POS_X, 0.0f, POS_Z);

    glScalef(
        MODEL_SCALE,
        MODEL_SCALE,
        MODEL_SCALE
    );

    // Enable local restaurant lighting
    setupRestaurantLighting();

    // Main building
    drawBuilding();

    // Contact shadows on the floor
  //  drawRestaurantShadows();

    // Doors and furniture
    drawDoor();
    drawFurniture();

    // Visible hanging lamps
    drawRestaurantLamps();

    drawNails();

    glPopMatrix();

    glPopAttrib();
}

// =====================================================
// BUILDING
// =====================================================

void Restaurant::drawBuilding() const
{
    // Foundation

    box(
        0, 0, 0,
        WIDTH, 0.30f, DEPTH,
        0.28f, 0.17f, 0.08f
    );

    // Interior floor

    box(
        0, 0.30f, 0,
        WIDTH - 0.4f, 0.12f, DEPTH - 0.4f,
        0.48f, 0.32f, 0.17f
    );

    // Back wall

    for (int i = 0; i < 10; i++)
    {
        plank(
            0,
            0.42f + i * 0.40f,
            BACK_Z,
            WIDTH,
            0.38f,
            0.30f,
            i
        );
    }

    

    // Side upper wooden sections

    for (int i = 0; i < 4; i++)
    {
        float y = 2.75f + i * 0.42f;

        plank(
            -7.85f, y, 0,
            0.30f, 0.39f, DEPTH - 0.3f,
            i
        );

        plank(
            7.85f, y, 0,
            0.30f, 0.39f, DEPTH - 0.3f,
            i + 1
        );
    }

    // Front facade

    drawFrontFacade();

    // Four wooden corner supports

    for (int x = -1; x <= 1; x += 2)
    {
        for (int z = -1; z <= 1; z += 2)
        {
            box(
                x * 7.85f,
                0.30f,
                z * 6.85f,
                0.42f,
                WALL_HEIGHT - 0.30f,
                0.42f,
                0.25f, 0.14f, 0.06f
            );
        }
    }

    drawRoof();
}

// =====================================================
// FRONT FACADE
// =====================================================

void Restaurant::drawFrontFacade() const
{
    // Top wooden section

    for (int i = 0; i < 4; i++)
    {
        plank(
            0,
            2.75f + i * 0.42f,
            FRONT_Z,
            WIDTH,
            0.39f,
            0.30f,
            i
        );
    }

    // Bottom wooden strip

    plank(
        0,
        0.30f,
        FRONT_Z,
        WIDTH,
        0.18f,
        0.30f,
        2
    );

    // Left wooden door frame

    box(
        -1.20f, 0.30f, FRONT_Z + 0.08f,
        0.18f, 2.45f, 0.24f,
        0.24f, 0.14f, 0.06f
    );

    // Right wooden door frame

    box(
        1.20f, 0.30f, FRONT_Z + 0.08f,
        0.18f, 2.45f, 0.24f,
        0.24f, 0.14f, 0.06f
    );

    // Door top frame

    box(
        0, 2.72f, FRONT_Z + 0.08f,
        2.55f, 0.18f, 0.24f,
        0.24f, 0.14f, 0.06f
    );

    // Side window frames

    for (int side = -1; side <= 1; side += 2)
    {
        float x = side * 4.45f;

        box(
            x, 0.30f, FRONT_Z + 0.08f,
            0.12f, 2.45f, 0.18f,
            0.25f, 0.15f, 0.07f
        );
    }
}

// =====================================================
// ROOF
// =====================================================

void Restaurant::drawRoof() const
{
    const int segments = 24;

    const float halfDepth = 7.25f;
    const float roofHeight = 2.0f;
    const float baseY = 4.45f;

    for (int i = 0; i < segments; i++)
    {
        float a1 = PI * i / segments;
        float a2 = PI * (i + 1) / segments;

        float z1 = -halfDepth * cosf(a1);
        float z2 = -halfDepth * cosf(a2);

        float y1 = baseY + roofHeight * sinf(a1);
        float y2 = baseY + roofHeight * sinf(a2);

        glColor3f(
            0.35f + (i % 3) * 0.025f,
            0.21f,
            0.10f
        );

        glBegin(GL_QUADS);

        glNormal3f(0, 1, 0);

        glVertex3f(-8.1f, y1, z1);
        glVertex3f(8.1f, y1, z1);
        glVertex3f(8.1f, y2, z2);
        glVertex3f(-8.1f, y2, z2);

        glEnd();
    }

    // Roof beams

    box(
        0, 4.35f, -7.25f,
        16.3f, 0.25f, 0.30f,
        0.23f, 0.13f, 0.06f
    );

    box(
        0, 4.35f, 7.25f,
        16.3f, 0.25f, 0.30f,
        0.23f, 0.13f, 0.06f
    );
}

// =====================================================
// DOOR
// Glass leaf with wooden frame
// =====================================================

void Restaurant::drawDoor() const
{
    glPushMatrix();

    // Hinge at left edge

    glTranslatef(
        -DOOR_HALF,
        0.0f,
        FRONT_Z + 0.10f
    );

    glRotatef(
        doorAngle,
        0, 1, 0
    );

    

    // Left door frame

    box(
        0.06f, DOOR_BOTTOM, 0,
        0.12f,
        DOOR_TOP - DOOR_BOTTOM,
        0.12f,
        0.24f, 0.14f, 0.06f
    );

    // Right door frame

    box(
        DOOR_HALF * 2.0f - 0.06f,
        DOOR_BOTTOM, 0,
        0.12f,
        DOOR_TOP - DOOR_BOTTOM,
        0.12f,
        0.24f, 0.14f, 0.06f
    );

    // Top door frame

    box(
        DOOR_HALF,
        DOOR_TOP - 0.06f,
        0,
        DOOR_HALF * 2.0f,
        0.12f,
        0.12f,
        0.24f, 0.14f, 0.06f
    );

    // Central wooden divider

    box(
        DOOR_HALF,
        DOOR_BOTTOM,
        0,
        0.08f,
        DOOR_TOP - DOOR_BOTTOM,
        0.12f,
        0.24f, 0.14f, 0.06f
    );

    // Handle

    box(
        DOOR_HALF * 2.0f - 0.24f,
        1.45f,
        0.10f,
        0.06f,
        0.20f,
        0.08f,
        1.0f, 0.75f, 0.15f
    );
   

    glPopMatrix();
}

// =====================================================
// NAILS
// =====================================================

void Restaurant::drawNails() const
{
    // Front upper wall

    for (float x = -7.3f; x <= 7.3f; x += 0.65f)
    {
        if (x > -1.35f && x < 1.35f)
            continue;

        // Avoid front window frames

        if (x > -4.55f && x < -4.35f)
            continue;

        if (x > 4.35f && x < 4.55f)
            continue;

        for (int row = 0; row < 4; row++)
        {
            float y = 2.75f + row * 0.42f + 0.195f;

            drawFrontNail(
                x, y,
                FRONT_Z + 0.17f
            );
        }
    }

    // Side walls

    for (float z = -6.5f; z <= 6.5f; z += 0.65f)
    {
        // Avoid corner supports

        if (z > 6.55f || z < -6.55f)
            continue;

        for (int row = 0; row < 4; row++)
        {
            float y = 2.75f + row * 0.42f + 0.195f;

            drawSideNail(
                -7.70f, y, z,
                false
            );

            drawSideNail(
                7.70f, y, z,
                true
            );
        }
    }
}



// =====================================================
// SMALL KITCHEN AREA
// Back-right corner
// =====================================================

// =====================================================
// SMALL KITCHEN ROOM
// =====================================================

static const float KITCHEN_LEFT = 1.5f;
static const float KITCHEN_RIGHT = 7.65f;
static const float KITCHEN_FRONT = -2.8f;
static const float KITCHEN_BACK = -6.85f;

static void drawKitchenArea()
{
    const float wallThickness = 0.18f;
    const float wallHeight = 2.8f;

    const float woodR = 0.38f;
    const float woodG = 0.23f;
    const float woodB = 0.12f;

    // LEFT WALL
    // Connects front wall to back wall

    box(
        KITCHEN_LEFT,
        0.30f,
        -4.85f,
        wallThickness,
        wallHeight,
        4.1f,
        woodR, woodG, woodB
    );

    // FRONT WALL - LEFT SECTION
    box(
        2.65f,
        0.30f,
        KITCHEN_FRONT,
        2.3f,
        wallHeight,
        wallThickness,
        woodR, woodG, woodB
    );

    // FRONT WALL - RIGHT SECTION
    box(
        6.65f,
        0.30f,
        KITCHEN_FRONT,
        2.0f,
        wallHeight,
        wallThickness,
        woodR, woodG, woodB
    );

    // ABOVE THE DOOR
    box(
        4.85f,
        2.35f,
        KITCHEN_FRONT,
        2.1f,
        0.7f,
        wallThickness,
        woodR, woodG, woodB
    );
}

// =====================================================
// KITCHEN DOOR
// =====================================================

static void drawKitchenDoor(float angle)
{
    const float doorWidth = 1.9f;
    const float doorHeight = 2.05f;

    glPushMatrix();

    // Left hinge
    glTranslatef(
        3.8f,
        0.30f,
        KITCHEN_FRONT
    );

    // Rotation around hinge
    glRotatef(angle, 0, 1, 0);

    // Door body
    box(
        doorWidth * 0.5f,
        0.0f,
        0.0f,
        doorWidth,
        doorHeight,
        0.10f,
        0.38f, 0.23f, 0.12f
    );

    // Handle
    box(
        doorWidth - 0.20f,
        0.95f,
        0.09f,
        0.07f,
        0.20f,
        0.08f,
        0.80f, 0.70f, 0.35f
    );

    glPopMatrix();
}

// =====================================================
// KITCHEN OVEN
// =====================================================





// =====================================================
// FURNITURE
// =====================================================

void Restaurant::drawFurniture() const
{
    // Kitchen room
    drawKitchenArea();

    // Kitchen door
    drawKitchenDoor(kitchenDoorAngle);

    // Dining area
    drawDiningSet(-3.0f, 2.4f);
    drawDiningSet(3.0f, 2.4f);

    // Kitchen equipment
    drawGriddle();
    drawKitchenTable();

    // Cashier boat
    drawCashierBoat();
}
// =====================================================
// TRANSPARENT OBJECTS
// =====================================================

void Restaurant::drawTransparent() const
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_CURRENT_BIT |
        GL_LIGHTING_BIT
    );

    glDisable(GL_TEXTURE_2D);

    // Avoid lighting washing out the glass color

    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    glDepthMask(GL_FALSE);

    glPushMatrix();

    glTranslatef(POS_X, 0, POS_Z);

    glScalef(
        MODEL_SCALE,
        MODEL_SCALE,
        MODEL_SCALE
    );

    // =========================================
    // FRONT GLASS
    // Positioned just outside the wooden wall
    // =========================================

    const float frontGlassZ = FRONT_Z + 0.17f;

    // Left window

    drawGlassPane(
        -7.55f, -1.32f,
        GLASS_BOTTOM, GLASS_TOP,
        frontGlassZ
    );

    // Right window

    drawGlassPane(
        1.32f, 7.55f,
        GLASS_BOTTOM, GLASS_TOP,
        frontGlassZ
    );

    // =========================================
    // LEFT SIDE GLASS
    // =========================================

    drawSideGlassPane(
        -7.69f,
        BACK_Z + 0.25f,
        FRONT_Z - 0.25f,
        GLASS_BOTTOM,
        GLASS_TOP,
        false
    );

    // =========================================
    // RIGHT SIDE GLASS
    // =========================================

    drawSideGlassPane(
        7.69f,
        BACK_Z + 0.25f,
        FRONT_Z - 0.25f,
        GLASS_BOTTOM,
        GLASS_TOP,
        true
    );
    // =========================================
// DOOR GLASS
// =========================================

    glPushMatrix();

    glTranslatef(
        -DOOR_HALF,
        0.0f,
        FRONT_Z + 0.10f
    );

    glRotatef(
        doorAngle,
        0, 1, 0
    );

    drawGlassPane(
        0.08f,
        DOOR_HALF * 2.0f - 0.08f,
        DOOR_BOTTOM,
        DOOR_TOP,
        0.0f
    );

    glPopMatrix();

    glPopMatrix();

    glDepthMask(GL_TRUE);

    glPopAttrib();
}
