#include <windows.h>
#include <gl.h>
#include <cmath>
#include "Harbor.h"
#include "texture.h"
#include "math3d.h"

namespace
{
    const float PI = 3.14159265f;
    const float DEG = 180.0f / PI;
    const float WATER_HEIGHT = 0.48f;

    // „” ÊÏ «·Ÿ·: √⁄·Ï »ﬁ·Ì· „‰ ﬁ„… «·„ÊÃ
    const float FLOOR_Y = -1.3f;
    const float SHADOW_Y = FLOOR_Y + 0.02f;
}

Harbor::Harbor()
{
    harborTime = 0.0f;
    woodTexture = 0;
}

void Harbor::init()
{
    woodTexture = LoadTexture("textures/wood.bmp");
}

void Harbor::update(float dt)
{
    if (dt < 0.0f)
        dt = 0.0f;

    if (dt > 0.1f)
        dt = 0.1f;

    harborTime += dt;
}

float Harbor::waveY(float x, float z) const
{
    return sinf(x * 0.8f + harborTime * 1.3f) * 0.09f
        + cosf(z * 0.6f + harborTime * 1.0f) * 0.06f;
}

// ’‰œÊﬁ „—ﬂ“Â (cx,cy,cz) Ê√»⁄«œÂ (sx,sy,sz)
void Harbor::drawBox(float cx, float cy, float cz,
    float sx, float sy, float sz) const
{
    float x1 = cx - sx / 2;
    float x2 = cx + sx / 2;

    float y1 = cy - sy / 2;
    float y2 = cy + sy / 2;

    float z1 = cz - sz / 2;
    float z2 = cz + sz / 2;

    glBegin(GL_QUADS);

    // Front
    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z2);
    glTexCoord2f(1, 0); glVertex3f(x2, y1, z2);
    glTexCoord2f(1, 1); glVertex3f(x2, y2, z2);
    glTexCoord2f(0, 1); glVertex3f(x1, y2, z2);

    // Back
    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(1, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(1, 1); glVertex3f(x1, y2, z1);
    glTexCoord2f(0, 1); glVertex3f(x2, y2, z1);

    // Right
    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x2, y1, z2);
    glTexCoord2f(1, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(1, 1); glVertex3f(x2, y2, z1);
    glTexCoord2f(0, 1); glVertex3f(x2, y2, z2);

    // Left
    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(1, 0); glVertex3f(x1, y1, z2);
    glTexCoord2f(1, 1); glVertex3f(x1, y2, z2);
    glTexCoord2f(0, 1); glVertex3f(x1, y2, z1);

    // Top
    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y2, z2);
    glTexCoord2f(1, 0); glVertex3f(x2, y2, z2);
    glTexCoord2f(1, 1); glVertex3f(x2, y2, z1);
    glTexCoord2f(0, 1); glVertex3f(x1, y2, z1);

    // Bottom
    glNormal3f(0, -1, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(1, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(1, 1); glVertex3f(x2, y1, z2);
    glTexCoord2f(0, 1); glVertex3f(x1, y1, z2);

    glEnd();
}

// ﬂ—… √Ê „Ã”„ »Ì÷ÊÌ
void Harbor::drawEllipsoid(float cx, float cy, float cz,
    float rx, float ry, float rz) const
{
    const int N = 20;

    for (int i = 0; i < N / 2; i++)
    {
        glBegin(GL_QUAD_STRIP);

        for (int j = 0; j <= N; j++)
        {
            for (int k = 0; k < 2; k++)
            {
                float a = -PI / 2 + PI * (i + k) / (N / 2);
                float b = 2 * PI * j / N;

                float x = cosf(a) * cosf(b);
                float y = sinf(a);
                float z = cosf(a) * sinf(b);

                float nx = x / rx;
                float ny = y / ry;
                float nz = z / rz;

                float len = sqrtf(nx * nx + ny * ny + nz * nz);

                glNormal3f(nx / len, ny / len, nz / len);

                glVertex3f(
                    cx + rx * x,
                    cy + ry * y,
                    cz + rz * z
                );
            }
        }

        glEnd();
    }
}

// «·—’Ì› «·»Õ—Ì
void Harbor::drawDock(bool shadow) const
{
    if (woodTexture != 0 && !shadow)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, woodTexture);
        glColor3f(1.0f, 1.0f, 1.0f);
    }

    // √·Ê«Õ «·”ÿÕ
    for (int i = 0; i < 18; i++)
    {
        // ·« Ÿ· ··√·Ê«Õ «· Ì Œ«—Ã «·„«¡
        if (shadow && -8.25f + i * 0.5f < -6.0f)
            continue;

        drawBox(
            0.0f,
            0.95f,
            -8.25f + i * 0.5f,
            1.4f,
            0.14f,
            0.46f
        );
    }

    if (woodTexture == 0)
        glColor3f(0.36f, 0.22f, 0.10f);

    // √⁄„œ… «·œ⁄„ (›Ì «·Ÿ· ‰√Œ– «·Ã“¡ «·–Ì ›Êﬁ «·„«¡ ›ﬁÿ)
    const float postZ[4] = {
        -5.0f, -2.9f, -0.8f, 1.1f
    };

    float bottom = shadow ? SHADOW_Y : FLOOR_Y;
    float height = 0.9f - bottom;
    float centerY = bottom + height / 2;

    for (int i = 0; i < 3; i++)
    {
        drawBox(-0.6f, centerY, postZ[i], 0.18f, height, 0.18f);
        drawBox(0.6f, centerY, postZ[i], 0.18f, height, 0.18f);
        drawBox(0.0f, 0.82f, postZ[i], 1.4f, 0.12f, 0.14f);
    }

    if (woodTexture != 0)
        glDisable(GL_TEXTURE_2D);
}

// Ã”„ «·ﬁ«—»
void Harbor::drawHull() const
{
    const float top[5][2] =
    {
        {-1.6f, -0.8f},
        { 1.0f, -0.8f},
        { 2.0f,  0.0f},
        { 1.0f,  0.8f},
        {-1.6f,  0.8f}
    };

    const float bot[5][2] =
    {
        {-1.3f, -0.5f},
        { 0.9f, -0.5f},
        { 1.5f,  0.0f},
        { 0.9f,  0.5f},
        {-1.3f,  0.5f}
    };

    glColor3f(0.75f, 0.12f, 0.08f);

    glBegin(GL_QUADS);

    for (int i = 0; i < 5; i++)
    {
        int j = (i + 1) % 5;

        float nx = top[j][1] - top[i][1];
        float nz = -(top[j][0] - top[i][0]);

        float len = sqrtf(nx * nx + nz * nz);

        glNormal3f(nx / len, 0, nz / len);

        glVertex3f(bot[i][0], -0.3f, bot[i][1]);
        glVertex3f(bot[j][0], -0.3f, bot[j][1]);
        glVertex3f(top[j][0], 0.4f, top[j][1]);
        glVertex3f(top[i][0], 0.4f, top[i][1]);
    }

    glEnd();

    // √”›· «·ﬁ«—»
    glBegin(GL_POLYGON);
    glNormal3f(0, -1, 0);

    for (int i = 0; i < 5; i++)
        glVertex3f(bot[i][0], -0.3f, bot[i][1]);

    glEnd();

    // ”ÿÕ «·ﬁ«—»
    glColor3f(0.80f, 0.62f, 0.38f);

    glBegin(GL_POLYGON);
    glNormal3f(0, 1, 0);

    for (int i = 4; i >= 0; i--)
        glVertex3f(top[i][0], 0.4f, top[i][1]);

    glEnd();
}

// «·ﬁ«—» «·„ Õ—ﬂ
void Harbor::drawBoat() const
{
    float a = harborTime * 0.25f;

    float x = 8.0f * cosf(a);
    float z = 4.5f + 2.5f * sinf(a);

    float yaw = atan2f(
        -2.5f * cosf(a),
        -8.0f * sinf(a)
    );

    float fx = cosf(yaw);
    float fz = -sinf(yaw);

    float sx = sinf(yaw);
    float sz = cosf(yaw);

    float pitch = atanf(
        (waveY(x + fx, z + fz) -
            waveY(x - fx, z - fz)) / 2
    ) * DEG;

    float roll = -atanf(
        (waveY(x + sx, z + sz) -
            waveY(x - sx, z - sz)) / 2
    ) * DEG;

    glPushMatrix();

    glTranslatef(x, WATER_HEIGHT + waveY(x, z), z);

    glRotatef(yaw * DEG, 0, 1, 0);
    glRotatef(pitch, 0, 0, 1);
    glRotatef(roll, 1, 0, 0);

    drawHull();

    // ÃÊ«‰» «·„ﬁ’Ê—…
    glColor3f(0.92f, 0.92f, 0.92f);

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            drawBox(
                -0.9f + i * 1.0f,
                0.85f,
                -0.45f + j * 0.9f,
                0.08f,
                0.9f,
                0.08f
            );
        }
    }

    // ”ﬁ› «·„ﬁ’Ê—…
    glColor3f(0.1f, 0.25f, 0.6f);

    drawBox(-0.4f, 1.35f, 0.0f,
        1.3f, 0.1f, 1.2f);

    // «·„ﬁ⁄œ Ê«·„ﬁÊœ
    glColor3f(0.4f, 0.22f, 0.1f);

    drawBox(-0.7f, 0.55f, 0.0f,
        0.35f, 0.3f, 0.5f);

    drawBox(0.0f, 0.65f, 0.0f,
        0.15f, 0.5f, 0.3f);

    glPopMatrix();
}

// ‰«›–… «·€Ê«’…
void Harbor::drawWindow(float x, float z, float alpha) const
{
    float n = (z > 0) ? 1.0f : -1.0f;

    for (int ring = 0; ring < 2; ring++)
    {
        float r = ring == 0 ? 0.22f : 0.15f;

        if (ring == 0)
            glColor4f(0.25f, 0.25f, 0.28f, alpha);
        else
            glColor4f(0.55f, 0.85f, 1.00f, alpha);

        glBegin(GL_TRIANGLE_FAN);

        glNormal3f(0, 0, n);

        glVertex3f(x, 0.0f, z + n * 0.01f * ring);

        for (int i = 0; i <= 20; i++)
        {
            float a = n * 2 * PI * i / 20;

            glVertex3f(
                x + r * cosf(a),
                r * sinf(a),
                z + n * 0.01f * ring
            );
        }

        glEnd();
    }
}

// «·€Ê«’… «·„ Õ—ﬂ…
void Harbor::drawSubmarine() const
{
    float s = 0.5f - 0.5f * cosf(harborTime * 0.45f);

    float depth = 2.0f * s;
    float alpha = 1.0f - depth / 1.8f;

    if (alpha <= 0.0f)
        return;

    glPushMatrix();

    glTranslatef(
        0,
        WATER_HEIGHT + 0.1f - depth,
        10
    );

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.95f, 0.72f, 0.08f, alpha);

    // Ã”„ «·€Ê«’…
    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= 24; i++)
    {
        float a = 2 * PI * i / 24;

        glNormal3f(0, cosf(a), sinf(a));

        glVertex3f(
            -1.0f,
            0.6f * cosf(a),
            0.6f * sinf(a)
        );

        glVertex3f(
            1.0f,
            0.6f * cosf(a),
            0.6f * sinf(a)
        );
    }

    glEnd();

    drawEllipsoid(1.0f, 0, 0, 0.6f, 0.6f, 0.6f);
    drawEllipsoid(-1.0f, 0, 0, 0.6f, 0.6f, 0.6f);

    // »—Ã «·€Ê«’…
    drawBox(0.1f, 0.75f, 0.0f,
        0.7f, 0.45f, 0.45f);

    // «·„‰Ÿ«—
    glColor4f(0.3f, 0.3f, 0.33f, alpha);

    drawBox(0.2f, 1.15f, 0.0f,
        0.08f, 0.4f, 0.08f);

    drawBox(0.3f, 1.33f, 0.0f,
        0.28f, 0.08f, 0.08f);

    // «·‰Ê«›–
    for (int i = -1; i <= 1; i++)
    {
        drawWindow(i * 0.6f, 0.61f, alpha);
        drawWindow(i * 0.6f, -0.61f, alpha);
    }

    // «·„—ÊÕ…
    glTranslatef(-1.68f, 0, 0);
    glRotatef(harborTime * 300.0f, 1, 0, 0);

    glColor4f(0.3f, 0.3f, 0.33f, alpha);

    drawBox(0, 0, 0, 0.08f, 0.8f, 0.14f);
    drawBox(0, 0, 0, 0.08f, 0.14f, 0.8f);

    glDisable(GL_BLEND);

    glPopMatrix();
}

// «·⁄Ê«„…
void Harbor::drawBuoy(float x, float z, float phase,
    float r, float g, float b) const
{
    float y = WATER_HEIGHT + waveY(x, z)
        + 0.07f * sinf(harborTime * 1.5f + phase);

    glPushMatrix();

    glTranslatef(x, y, z);

    glRotatef(
        8.0f * sinf(harborTime * 1.2f + phase),
        0, 0, 1
    );

    glColor3f(r, g, b);

    drawEllipsoid(0, 0.1f, 0,
        0.45f, 0.4f, 0.45f);

    glColor3f(0.95f, 0.95f, 0.95f);

    drawEllipsoid(0, 0.18f, 0,
        0.47f, 0.07f, 0.47f);

    drawBox(0, 0.7f, 0,
        0.07f, 0.5f, 0.07f);

    glColor3f(r, g, b);

    drawEllipsoid(0, 1.0f, 0,
        0.13f, 0.13f, 0.13f);

    glPopMatrix();
}

// ”ÿÕ «·„«¡
void Harbor::drawWater() const
{
    const float step = 0.5f;

    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);

    for (float x = -12.0f; x < 12.0f; x += step)
    {
        glBegin(GL_QUAD_STRIP);

        for (float z = -6.0f; z <= 20.0f; z += step)
        {
            for (int k = 0; k < 2; k++)
            {
                float vx = x + k * step;
                float h = waveY(vx, z);

                glColor4f(
                    0.04f,
                    0.36f + h,
                    0.60f + h,
                    0.45f
                );

                glVertex3f(
                    vx,
                    WATER_HEIGHT + h,
                    z
                );
            }
        }

        glEnd();
    }

    glDepthMask(GL_TRUE);
}

void Harbor::drawSeaSeaFloor() const
{
    glColor3f(0.86f, 0.74f, 0.48f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (float x = -12.0f; x < 12.0f; x += 1.0f)
    {
        glBegin(GL_QUAD_STRIP);
        for (float z = -8.0f; z <= 10.0f; z += 1.0f)
        {
            glVertex3f(x, FLOOR_Y, z);
            glVertex3f(x + 1.0f, FLOOR_Y, z);
        }
        glEnd();
    }
}

void Harbor::drawShadows() const
{
    M3DVector3f points[3] = {
        { 0.0f, SHADOW_Y, 1.0f },
        { 1.0f, SHADOW_Y, 0.0f },
        { 0.0f, SHADOW_Y, 0.0f }
    };
    GLfloat sunDirection[4] = { 0.3f, 1.0f, 0.5f, 0.0f };

    M3DVector4f plane;
    M3DMatrix44f shadowMat;
    m3dGetPlaneEquation(plane, points[0], points[1], points[2]);
    m3dMakePlanarShadowMatrix(shadowMat, plane, sunDirection);

    const GLfloat black[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const GLfloat shade[] = { 0.30f, 0.27f, 0.20f, 1.0f };  // —„· œ«ﬂ‰

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glEnable(GL_LIGHTING);
    glDisable(GL_COLOR_MATERIAL);      // · Ã«Â· √·Ê«‰ «·ﬁ«—»
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, black);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, shade);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);

    glPushMatrix();
    glMultMatrixf((GLfloat*)shadowMat);
    drawDock(true);
    drawBoat();
    glPopMatrix();

    glPopAttrib();
}

// —”„ «·„Ì‰«¡ ﬂ«„·«
void Harbor::draw() const
{
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);

    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);

    glTranslated(0, -7, 140);
    glScaled(7, 7, 7);

	drawSeaSeaFloor();
    drawShadows();
    drawDock();

    drawBoat();

    drawBuoy(
        4.0f, -1.0f, 0.0f,
        0.90f, 0.08f, 0.05f
    );

    drawBuoy(
        7.0f, -3.5f, 2.0f,
        1.00f, 0.85f, 0.05f
    );

    drawSubmarine();

    // «·„«¡ Ìı—”„ √ŒÌ—« ﬂ„« ›Ì «·„·› «·√’·Ì
    drawWater();

    // «·Ÿ· »⁄œ «·„«¡ Õ Ï ·« Ì€ÿÌÂ
    

    glPopMatrix();
    glPopAttrib();
}