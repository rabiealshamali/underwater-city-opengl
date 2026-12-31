
#include <windows.h>
#include <GL/gl.h>

#include "../include/Environment.h"

namespace
{
    // Underwater background and fog color.
    const GLfloat waterColor[] = {
        0.06f, 0.40f, 0.58f, 1.0f
    };

    // General lighting settings.
    const GLfloat ambient[] = {
        0.48f, 0.56f, 0.68f, 1.0f
    };

    const GLfloat diffuse[] = {
        0.66f, 0.64f, 0.56f, 1.0f
    };

    // Directional sunlight.
    const GLfloat sunDirection[] = {
        0.3f, 1.0f, 0.5f, 0.0f
    };
}

void Environment::init()
{
    // Set underwater background color.
    glClearColor(
        waterColor[0],
        waterColor[1],
        waterColor[2],
        1.0f
    );

    // Enable global lighting.
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Allow glColor() to affect object materials.
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(
        GL_FRONT_AND_BACK,
        GL_AMBIENT_AND_DIFFUSE
    );

    // Enable underwater fog.
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogfv(GL_FOG_COLOR, waterColor);

    glFogf(GL_FOG_START, 30.0f);
    glFogf(GL_FOG_END, 100.0f);

    glHint(GL_FOG_HINT, GL_NICEST);
}

void Environment::updateLighting()
{
    glLightfv(GL_LIGHT0, GL_POSITION, sunDirection);
}
