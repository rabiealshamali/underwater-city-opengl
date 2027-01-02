#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include "../include/Harbor.h"
#include "../include/texture.h"

// —ﬁ„ Œ«„… «·Œ‘» (0 = √·Ê«‰ ›ﬁÿ)
unsigned int harborWoodTex = LoadTexture("../textures/wood.bmp",255);

namespace
{
    const float PI = 3.14159265f;
    const float DEG = 180.0f / PI;
    const float WATER_HEIGHT = 0.48f;

    float harborTime = 0.0f;

    float WaveY(float x, float z)
    {
        return sinf(x * 0.8f + harborTime * 1.3f) * 0.09f
            + cosf(z * 0.6f + harborTime * 1.0f) * 0.06f;
    }

    // ’‰œÊﬁ „—ﬂ“Â (cx,cy,cz) Ê√»⁄«œÂ (sx,sy,sz)
    void drawBox(float cx, float cy, float cz, float sx, float sy, float sz)
    {
        float x1 = cx - sx / 2, x2 = cx + sx / 2;
        float y1 = cy - sy / 2, y2 = cy + sy / 2;
        float z1 = cz - sz / 2, z2 = cz + sz / 2;

        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glTexCoord2f(0, 0); glVertex3f(x1, y1, z2);
        glTexCoord2f(1, 0); glVertex3f(x2, y1, z2);
        glTexCoord2f(1, 1); glVertex3f(x2, y2, z2);
        glTexCoord2f(0, 1); glVertex3f(x1, y2, z2);
        glNormal3f(0, 0, -1);
        glTexCoord2f(0, 0); glVertex3f(x2, y1, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y1, z1);
        glTexCoord2f(1, 1); glVertex3f(x1, y2, z1);
        glTexCoord2f(0, 1); glVertex3f(x2, y2, z1);
        glNormal3f(1, 0, 0);
        glTexCoord2f(0, 0); glVertex3f(x2, y1, z2);
        glTexCoord2f(1, 0); glVertex3f(x2, y1, z1);
        glTexCoord2f(1, 1); glVertex3f(x2, y2, z1);
        glTexCoord2f(0, 1); glVertex3f(x2, y2, z2);
        glNormal3f(-1, 0, 0);
        glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y1, z2);
        glTexCoord2f(1, 1); glVertex3f(x1, y2, z2);
        glTexCoord2f(0, 1); glVertex3f(x1, y2, z1);
        glNormal3f(0, 1, 0);
        glTexCoord2f(0, 0); glVertex3f(x1, y2, z2);
        glTexCoord2f(1, 0); glVertex3f(x2, y2, z2);
        glTexCoord2f(1, 1); glVertex3f(x2, y2, z1);
        glTexCoord2f(0, 1); glVertex3f(x1, y2, z1);
        glNormal3f(0, -1, 0);
        glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
        glTexCoord2f(1, 0); glVertex3f(x2, y1, z1);
        glTexCoord2f(1, 1); glVertex3f(x2, y1, z2);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z2);
        glEnd();
    }

    // ﬂ—… √Ê „Ã”„ »Ì÷ÊÌ
    void drawEllipsoid(float cx, float cy, float cz,
        float rx, float ry, float rz)
    {
        const int N = 20;
        for (int i = 0; i < N / 2; i++)
        {
            glBegin(GL_QUAD_STRIP);
            for (int j = 0; j <= N; j++)
                for (int k = 0; k < 2; k++)
                {
                    float a = -PI / 2 + PI * (i + k) / (N / 2);
                    float b = 2 * PI * j / N;
                    float x = cosf(a) * cosf(b), y = sinf(a), z = cosf(a) * sinf(b);
                    float nx = x / rx, ny = y / ry, nz = z / rz;
                    float len = sqrtf(nx * nx + ny * ny + nz * nz);
                    glNormal3f(nx / len, ny / len, nz / len);
                    glVertex3f(cx + rx * x, cy + ry * y, cz + rz * z);
                }
            glEnd();
        }
    }

    void drawDock()
    {
        if (harborWoodTex != 0)
        {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, harborWoodTex);
            glColor3f(1.0f, 1.0f, 1.0f);
        }

        // √·Ê«Õ «·”ÿÕ: „‰ «·Ì«»”… ≈·Ï ›Êﬁ «·„«¡
        for (int i = 0; i < 18; i++)
        {
            if (harborWoodTex == 0)
            {
                if (i % 2 == 0) glColor3f(0.60f, 0.40f, 0.20f);
                else            glColor3f(0.52f, 0.33f, 0.16f);
            }
            drawBox(0.0f, 0.95f, -8.25f + i * 0.5f, 1.4f, 0.14f, 0.46f);
        }

        if (harborWoodTex == 0) glColor3f(0.36f, 0.22f, 0.10f);

        // √⁄„œ… «·œ⁄„  Õ  «·Ã“¡ «·„„ œ ›Êﬁ «·„«¡ ›ﬁÿ
        const float postZ[4] = { -5.0f, -2.9f, -0.8f, 1.1f };
        for (int i = 0; i < 3; i++)
        {
            drawBox(-0.6f, -0.2f, postZ[i], 0.18f, 2.2f, 0.18f);
            drawBox(0.6f, -0.2f, postZ[i], 0.18f, 2.2f, 0.18f);
            drawBox(0.0f, 0.82f, postZ[i], 1.4f, 0.12f, 0.14f);
        }
        glDisable(GL_TEXTURE_2D);
    }

    void drawHull()
    {
        const float top[5][2] =
        { {-1.6f,-0.8f}, {1.0f,-0.8f}, {2.0f,0}, {1.0f,0.8f}, {-1.6f,0.8f} };
        const float bot[5][2] =
        { {-1.3f,-0.5f}, {0.9f,-0.5f}, {1.5f,0}, {0.9f,0.5f}, {-1.3f,0.5f} };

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

        glBegin(GL_POLYGON);
        glNormal3f(0, -1, 0);
        for (int i = 0; i < 5; i++) glVertex3f(bot[i][0], -0.3f, bot[i][1]);
        glEnd();

        glColor3f(0.80f, 0.62f, 0.38f);
        glBegin(GL_POLYGON);
        glNormal3f(0, 1, 0);
        for (int i = 4; i >= 0; i--) glVertex3f(top[i][0], 0.4f, top[i][1]);
        glEnd();
    }

    void drawBoat()
    {
        // „”«— »Ì÷ÊÌ œ«Œ· ÕœÊœ «·„«¡
        float a = harborTime * 0.25f;
        float x = 8.0f * cosf(a);
        float z = 4.5f + 2.5f * sinf(a);
        float yaw = atan2f(-2.5f * cosf(a), -8.0f * sinf(a));

        float fx = cosf(yaw), fz = -sinf(yaw);   // « Ã«Â «·„ﬁœ„…
        float sx = sinf(yaw), sz = cosf(yaw);   // Ã«‰» «·ﬁ«—»
        float pitch = atanf((WaveY(x + fx, z + fz) - WaveY(x - fx, z - fz)) / 2) * DEG;
        float roll = -atanf((WaveY(x + sx, z + sz) - WaveY(x - sx, z - sz)) / 2) * DEG;

        glPushMatrix();

        glTranslatef(x, WATER_HEIGHT + WaveY(x, z), z);
        glRotatef(yaw * DEG, 0, 1, 0);
        glRotatef(pitch, 0, 0, 1);
        glRotatef(roll, 1, 0, 0);

        drawHull();
        glColor3f(0.92f, 0.92f, 0.92f);              // „ﬁ’Ê—… „› ÊÕ…
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                drawBox(-0.9f + i * 1.0f, 0.85f, -0.45f + j * 0.9f, 0.08f, 0.9f, 0.08f);
        glColor3f(0.1f, 0.25f, 0.6f);
        drawBox(-0.4f, 1.35f, 0.0f, 1.3f, 0.1f, 1.2f);
        glColor3f(0.4f, 0.22f, 0.1f);
        drawBox(-0.7f, 0.55f, 0.0f, 0.35f, 0.3f, 0.5f);  // „ﬁ⁄œ
        drawBox(0.0f, 0.65f, 0.0f, 0.15f, 0.5f, 0.3f);  // „ﬁÊœ
        glPopMatrix();
    }

    // ‰«›–… œ«∆—Ì… ⁄·Ï «·Ã«‰»
    void drawWindow(float x, float z, float alpha)
    {
        float n = (z > 0) ? 1.0f : -1.0f;
        for (int ring = 0; ring < 2; ring++)
        {
            float r = ring == 0 ? 0.22f : 0.15f;
            if (ring == 0) glColor4f(0.25f, 0.25f, 0.28f, alpha);
            else           glColor4f(0.55f, 0.85f, 1.00f, alpha);

            glBegin(GL_TRIANGLE_FAN);
            glNormal3f(0, 0, n);
            glVertex3f(x, 0.0f, z + n * 0.01f * ring);
            for (int i = 0; i <= 20; i++)
            {
                float a = n * 2 * PI * i / 20;
                glVertex3f(x + r * cosf(a), r * sinf(a), z + n * 0.01f * ring);
            }
            glEnd();
        }
    }

    void drawSubmarine()
    {
        // s   €Ì— »”·«”…: 0 ⁄·Ï «·”ÿÕ Ê1 ›Ì √⁄„ﬁ ‰ﬁÿ…
        float s = 0.5f - 0.5f * cosf(harborTime * 0.45f);
        float depth = 2.0f * s;
        float alpha = 1.0f - depth / 1.8f;        //   ·«‘Ï „⁄ «·‰“Ê·
        if (alpha <= 0.0f) return;

        glPushMatrix();
        glTranslatef(-6.0f, WATER_HEIGHT + 0.1f - depth, -2.5f);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.95f, 0.72f, 0.08f, alpha);
        glBegin(GL_QUAD_STRIP);                   // «·Ã”„ «·√”ÿÊ«‰Ì
        for (int i = 0; i <= 24; i++)
        {
            float a = 2 * PI * i / 24;
            glNormal3f(0, cosf(a), sinf(a));
            glVertex3f(-1.0f, 0.6f * cosf(a), 0.6f * sinf(a));
            glVertex3f(1.0f, 0.6f * cosf(a), 0.6f * sinf(a));
        }
        glEnd();
        drawEllipsoid(1.0f, 0, 0, 0.6f, 0.6f, 0.6f);   // «·„ﬁœ„…
        drawEllipsoid(-1.0f, 0, 0, 0.6f, 0.6f, 0.6f);   // «·„ƒŒ—…

        drawBox(0.1f, 0.75f, 0.0f, 0.7f, 0.45f, 0.45f); // «·»—Ã
        glColor4f(0.3f, 0.3f, 0.33f, alpha);
        drawBox(0.2f, 1.15f, 0.0f, 0.08f, 0.4f, 0.08f); // «·„‰Ÿ«—
        drawBox(0.3f, 1.33f, 0.0f, 0.28f, 0.08f, 0.08f);

        for (int i = -1; i <= 1; i++)
        {
            drawWindow(i * 0.6f, 0.61f, alpha);
            drawWindow(i * 0.6f, -0.61f, alpha);
        }

        glTranslatef(-1.68f, 0, 0);               // «·„—ÊÕ…
        glRotatef(harborTime * 300.0f, 1, 0, 0);
        glColor4f(0.3f, 0.3f, 0.33f, alpha);
        drawBox(0, 0, 0, 0.08f, 0.8f, 0.14f);
        drawBox(0, 0, 0, 0.08f, 0.14f, 0.8f);

        glDisable(GL_BLEND);
        glPopMatrix();
    }

    void drawBuoy(float x, float z, float phase, float r, float g, float b)
    {
        float y = WATER_HEIGHT + WaveY(x, z)
            + 0.07f * sinf(harborTime * 1.5f + phase);

        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(8.0f * sinf(harborTime * 1.2f + phase), 0, 0, 1);

        glColor3f(r, g, b);
        drawEllipsoid(0, 0.1f, 0, 0.45f, 0.4f, 0.45f);
        glColor3f(0.95f, 0.95f, 0.95f);
        drawEllipsoid(0, 0.18f, 0, 0.47f, 0.07f, 0.47f);  // ‘—Ìÿ √»Ì÷
        drawBox(0, 0.7f, 0, 0.07f, 0.5f, 0.07f);
        glColor3f(r, g, b);
        drawEllipsoid(0, 1.0f, 0, 0.13f, 0.13f, 0.13f);
        glPopMatrix();
    }

    void drawWater()
    {
        const float step = 0.5f;

        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        for (float x = -12.0f; x < 12.0f; x += step)
        {
            glBegin(GL_QUAD_STRIP);
            for (float z = -6.0f; z <= 10.0f; z += step)
            {
                for (int k = 0; k < 2; k++)
                {
                    float vx = x + k * step, h = WaveY(vx, z);
                    glColor4f(0.04f, 0.36f + h, 0.60f + h, 0.65f);
                    glVertex3f(vx, WATER_HEIGHT + h, z);
                }
            }
            glEnd();
        }
        glDepthMask(GL_TRUE);
    }
}

void updateHarbor(float dt)
{
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.1f) dt = 0.1f;
    harborTime += dt;
}

void drawHarbor()
{
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glTranslated(0, -9, 160);
    glScaled(10, 10, 10);
    //drawLand();
    drawDock();
    drawBoat();
    drawBuoy(4.0f, -1.0f, 0.0f, 0.90f, 0.08f, 0.05f);   // Õ„—«¡
    drawBuoy(7.0f, -3.5f, 2.0f, 1.00f, 0.85f, 0.05f);   // ’›—«¡
    drawSubmarine();
    drawWater();     // «·„«¡ «·‘›«› √ŒÌ—«

    glPopAttrib();
}