#include <windows.h>
#include <GL/gl.h>
#include <cmath>

#include "../include/Bubbles.h"

Bubbles::Bubbles() : time(0.0f)
{
}

void Bubbles::addSource(
    float x,
    float y,
    float z,
    int count,
    float maxHeight,
    float speed
)
{
    if (count <= 0 || maxHeight <= 0.0f || speed <= 0.0f)
        return;

    Source source;

    source.x = x;
    source.y = y;
    source.z = z;
    source.count = count;
    source.maxHeight = maxHeight;
    source.speed = speed;

    sources.push_back(source);
}

void Bubbles::update(float dt)
{
    time += dt;
}

void Bubbles::drawTransparent() const
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_POINT_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_POINT_SMOOTH);
    glDepthMask(GL_FALSE);

    glPointSize(5.0f);

    glBegin(GL_POINTS);

    for (const Source& source : sources)
    {
        for (int i = 0; i < source.count; ++i)
        {
            float height = fmodf(
                time * source.speed +
                i * (source.maxHeight / source.count),
                source.maxHeight
            );

            float alpha = 0.8f * (1.0f - height / source.maxHeight);

            float offsetX = 0.3f * sinf(height * 3.0f + i);
            float offsetZ = 0.3f * cosf(height * 2.0f + i);

            glColor4f(0.85f, 0.97f, 1.0f, alpha);

            glVertex3f(
                source.x + offsetX,
                source.y + height,
                source.z + offsetZ
            );
        }
    }

    glEnd();

    glPopAttrib();
}