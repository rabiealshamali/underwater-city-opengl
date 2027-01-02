
#pragma once

#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>

// Indoor lights of one house.
// GL_LIGHT0 stays the sun.
class RoomLight
{
public:

    // Call at the start of draw(), before any transform.
    //
    // allowIndoorDim:
    // Controls whether this house is allowed to dim the sun.
    //

    void begin(
        float houseX,
        float houseZ,
        float radius,
        float sunInside = 0.15f,
		float height = 0.0f
    ) const
    {
        GLfloat m[16];

        glGetFloatv(GL_MODELVIEW_MATRIX, m);

        // Camera world position
        float ex = -(m[0] * m[12] +
            m[1] * m[13] +
            m[2] * m[14]);

        float ey = -(m[4] * m[12] +
            m[5] * m[13] +
            m[6] * m[14]);

        float ez = -(m[8] * m[12] +
            m[9] * m[13] +
            m[10] * m[14]);

        float dx = ex - houseX;
        float dy = ey;
        float dz = ez - houseZ;

        float d2 = dx * dx + dz * dz;

        // Check whether the camera is actually inside the rock.
        float distance3D = dx * dx + dy * dy + dz * dz;

        bool inside = height > 0.0f
            ? (d2 < (radius - 0.25f) * (radius - 0.25f) && ey < height)
            : (distance3D < (radius - 0.25f) * (radius - 0.25f));

        // L: Light on/off
        bool key = (GetAsyncKeyState('J') & 0x8000) != 0;

        if (key && !wasDown &&
            d2 < (radius + 1) * (radius + 1))
        {
            on = !on;
        }

        wasDown = key;

        // K: Next colour
        bool next = (GetAsyncKeyState('K') & 0x8000) != 0;

        if (next && !wasNext &&
            d2 < (radius + 1) * (radius + 1))
        {
            colour = (colour + 1) % 4;
        }

        wasNext = next;

        glPushAttrib(
            GL_LIGHTING_BIT |
            GL_ENABLE_BIT |
            GL_TEXTURE_BIT
        );

        glEnable(GL_NORMALIZE);

        glTexEnvi(
            GL_TEXTURE_ENV,
            GL_TEXTURE_ENV_MODE,
            GL_MODULATE
        );

        // Dim sunlight only when the camera is inside.
        // Dome open/closed state does not affect this test.
        if (inside)
        {
            GLfloat sun[] = {
                sunInside,
                sunInside,
                sunInside,
                1.0f
            };

            GLfloat amb[] = {
                0.2f + sunInside * 0.4f,
                0.22f + sunInside * 0.4f,
                0.28f + sunInside * 0.4f,
                1.0f
            };

            glLightfv(GL_LIGHT0, GL_DIFFUSE, sun);

            glLightModelfv(
                GL_LIGHT_MODEL_AMBIENT,
                amb
            );
        }
    }



    // Point light.
    void point(
        GLenum id,
        float x,
        float y,
        float z,
        float r,
        float g,
        float b,
        bool tintable = true
    ) const
    {
        if (!on)
            return;

        if (tintable && colour > 0)
        {
            const float* c = pick();

            r = c[0];
            g = c[1];
            b = c[2];
        }

        GLfloat pos[] = { x, y, z, 1.0f };

        GLfloat color[] = {
            r, g, b, 1.0f
        };

        GLfloat black[] = {
            0.0f, 0.0f, 0.0f, 1.0f
        };

        glLightfv(id, GL_POSITION, pos);

        glLightfv(id, GL_DIFFUSE, color);

        glLightfv(id, GL_AMBIENT, black);

        glLightf(id, GL_SPOT_CUTOFF, 180);

        glLightf(id, GL_CONSTANT_ATTENUATION, 0.6f);

        glLightf(id, GL_LINEAR_ATTENUATION, 0.15f);

        glLightf(id, GL_QUADRATIC_ATTENUATION, 0.03f);

        glEnable(id);
    }


    // Spotlight.
    void spot(
        GLenum id,
        float x,
        float y,
        float z,
        float dx,
        float dy,
        float dz,
        float cutoff,
        float r,
        float g,
        float b
    ) const
    {
        if (!on)
            return;

        point(id, x, y, z, r, g, b);

        GLfloat dir[] = {
            dx, dy, dz
        };

        glLightfv(id, GL_SPOT_DIRECTION, dir);

        glLightf(id, GL_SPOT_CUTOFF, cutoff);

        glLightf(id, GL_SPOT_EXPONENT, 4);
    }


    // Lamp bulb.
    void bulb(
        float x,
        float y,
        float z,
        float radius,
        float sy = 1.0f,
		float sunInside = 0.15f,
        float hight = 0.0f
    ) const
    {
        glPushAttrib(
            GL_ENABLE_BIT |
            GL_CURRENT_BIT
        );

        glDisable(GL_TEXTURE_2D);

        if (on)
        {
            glDisable(GL_LIGHTING);

            glColor3fv(pick());
        }
        else
        {
            glColor3f(
                0.25f,
                0.25f,
                0.28f
            );
        }

        GLUquadric* q = gluNewQuadric();

        glPushMatrix();

        glTranslatef(x, y, z);

        glScalef(1, sy, 1);

        gluSphere(
            q,
            radius,
            16,
            16
        );

        glPopMatrix();

        gluDeleteQuadric(q);

        glPopAttrib();
    }


    // Restore previous OpenGL states.
    void end() const
    {
        glPopAttrib();
    }


    bool isOn() const
    {
        return on;
    }


private:

    const float* pick() const
    {
        static const float c[4][3] =
        {
            { 1.0f, 0.85f, 0.4f },
            { 1.0f, 0.25f, 0.2f },
            { 0.25f, 1.0f, 0.4f },
            { 0.3f, 0.5f, 1.0f }
        };

        return c[colour];
    }


    mutable bool on = true;

    mutable bool wasDown = false;

    mutable bool wasNext = false;

    mutable int colour = 0;
};
