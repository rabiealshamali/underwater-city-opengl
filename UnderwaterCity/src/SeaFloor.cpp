#include <windows.h>
#include <GL/gl.h>
#include "SeaFloor.h"

void SeaFloor::draw() const
{
    glColor3f(0.85f, 0.75f, 0.50f);
    glBegin(GL_QUADS);
    glVertex3f(-20.0f, 0.0f, 20.0f);
    glVertex3f(20.0f, 0.0f, 20.0f);
    glVertex3f(20.0f, 0.0f, -20.0f);
    glVertex3f(-20.0f, 0.0f, -20.0f);
    glEnd();

    glColor3f(0.6f, 0.5f, 0.3f);
    glBegin(GL_LINES);
    for (int i = -20; i <= 20; i += 4)
    {
        glVertex3i(i, 0, -20);   glVertex3i(i, 0, 20);
        glVertex3i(-20, 0, i);   glVertex3i(20, 0, i);
    }
    glEnd();
}