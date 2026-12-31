#include <windows.h>
#include <GL/gl.h>
#include "../include/House.h"

void House::draw() const
{
    glColor3f(1.0f, 0.0f, 0.0f);

    glBegin(GL_QUADS);

    glVertex3f(-2, 0, 0);
    glVertex3f(2, 0, 0);
    glVertex3f(2, 4, 0);
    glVertex3f(-2, 4, 0);

    glEnd();
}