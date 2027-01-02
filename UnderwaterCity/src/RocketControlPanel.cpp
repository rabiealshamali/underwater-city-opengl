#include <windows.h>
#include <cmath>
#include <../include/GL.H>
#include "../include/RocketControlPanel.h"
#include "../include/texture.h"
#include "../include/math3d.h"
#include <GL/glu.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
// Local coordinates of the whole station:
// +X = operator's right, +Y = up, +Z = toward the operator (front).
static const float CONTROL_PANEL_SCALE = 1.40f;

static bool drawingShadow = false;        // true: ignore the object's colors

bool RocketControlPanel::hitTestLaunchButton(
    int mouseX,
    int mouseY) const
{
    GLdouble modelview[16];
    GLdouble projection[16];
    GLint viewport[4];

    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);
    glGetIntegerv(GL_VIEWPORT, viewport);

    // Transform to the control panel
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);
    glScalef(CONTROL_PANEL_SCALE, CONTROL_PANEL_SCALE, CONTROL_PANEL_SCALE);

    // Same transformation used by DrawDeckControls
    glTranslatef(0.0f, 1.08f, 0.35f);
    glRotatef(18.92f, 1.0f, 0.0f, 0.0f);

    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);

    glPopMatrix();

    // Four corners of the launch button's top surface
    const float corners[4][3] =
    {
        { 0.88f, 0.08f, -0.12f },
        { 1.12f, 0.08f, -0.12f },
        { 1.12f, 0.08f,  0.12f },
        { 0.88f, 0.08f,  0.12f }
    };

    GLdouble screenX[4];
    GLdouble screenY[4];

    for (int i = 0; i < 4; i++)
    {
        GLdouble screenZ;

        if (gluProject(
            corners[i][0],
            corners[i][1],
            corners[i][2],
            modelview,
            projection,
            viewport,
            &screenX[i],
            &screenY[i],
            &screenZ) != GL_TRUE)
        {
            return false;
        }
    }

    // Windows mouse coordinates start at the top-left.
    double clickX = mouseX;
    double clickY = viewport[1] + viewport[3] - 1 - mouseY;

    // Point-in-polygon test
    bool inside = false;

    for (int i = 0, j = 3; i < 4; j = i++)
    {
        if ((screenY[i] > clickY) != (screenY[j] > clickY) &&
            clickX < (screenX[j] - screenX[i]) *
            (clickY - screenY[i]) /
            (screenY[j] - screenY[i]) + screenX[i])
        {
            inside = !inside;
        }
    }

    return inside;
}

// ==================================================
// COLORS AND BASIC SHAPES
// ==================================================

static void SetPanelColor(float r, float g, float b)
{
    if (drawingShadow)    // keep the black set by drawShadow()
        return;

    GLfloat color[] = { r, g, b, 1.0f };

    glColor3f(r, g, b);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, color);
}

// Box centered on the origin. Faces are counter-clockwise from outside.
static void DrawPanelBox(float width, float height, float depth)
{
    float x = width / 2.0f;
    float y = height / 2.0f;
    float z = depth / 2.0f;

    glBegin(GL_QUADS);

    // Front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-x, -y, z); glVertex3f(x, -y, z);
    glVertex3f(x, y, z);   glVertex3f(-x, y, z);

    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(x, -y, -z); glVertex3f(-x, -y, -z);
    glVertex3f(-x, y, -z); glVertex3f(x, y, -z);

    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-x, -y, -z); glVertex3f(-x, -y, z);
    glVertex3f(-x, y, z);   glVertex3f(-x, y, -z);

    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(x, -y, z);  glVertex3f(x, -y, -z);
    glVertex3f(x, y, -z);  glVertex3f(x, y, z);

    // Top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-x, y, z);  glVertex3f(x, y, z);
    glVertex3f(x, y, -z);  glVertex3f(-x, y, -z);

    // Bottom
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-x, -y, -z); glVertex3f(x, -y, -z);
    glVertex3f(x, -y, z);   glVertex3f(-x, -y, z);

    glEnd();
}

static void DrawBoxAt(float x, float y, float z, float w, float h, float d)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    DrawPanelBox(w, h, d);
    glPopMatrix();
}

// ==================================================
// DESK
// ==================================================

static void DrawDeskLeg(float x, float z)
{
    glPushMatrix();

    glTranslatef(x, 0.39f, z);

    DrawPanelBox(0.18f, 0.78f, 0.18f);

    glPopMatrix();
}

static void DrawDesk()
{
    // Wooden tabletop
    SetPanelColor(0.45f, 0.24f, 0.10f);

    glPushMatrix();

    glTranslatef(0.0f, 0.78f, 0.0f);

    DrawPanelBox(4.0f, 0.16f, 1.8f);

    glPopMatrix();

    // Desk legs
    SetPanelColor(0.28f, 0.14f, 0.07f);

    DrawDeskLeg(-1.75f, -0.72f);
    DrawDeskLeg( 1.75f, -0.72f);
    DrawDeskLeg(-1.75f,  0.72f);
    DrawDeskLeg( 1.75f,  0.72f);
}

// ==================================================
// CONSOLE BODY AND TILTED CONTROL DECK
// ==================================================

static void DrawControlPanelBody()
{
    // Upright back cabinet: y from 0.86 to 2.50, front face at z = 0
    SetPanelColor(0.25f, 0.25f, 0.30f);
    DrawBoxAt(0.0f, 1.68f, -0.35f, 2.8f, 1.64f, 0.70f);

    // Top trim
    SetPanelColor(0.95f, 0.45f, 0.10f);
    DrawBoxAt(0.0f, 2.53f, -0.35f, 2.9f, 0.06f, 0.76f);
}

// Sloped wedge: height 1.20 at the back (z = 0), 0.96 at the front (z = 0.70)
static void DrawControlDeck()
{
    const float w = 1.4f;

    SetPanelColor(0.38f, 0.40f, 0.46f);

    glBegin(GL_QUADS);

    // Sloped surface
    glNormal3f(0.0f, 0.946f, 0.324f);
    glVertex3f(-w, 1.20f, 0.0f);  glVertex3f(-w, 0.96f, 0.70f);
    glVertex3f(w, 0.96f, 0.70f);  glVertex3f(w, 1.20f, 0.0f);

    // Front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-w, 0.86f, 0.70f); glVertex3f(w, 0.86f, 0.70f);
    glVertex3f(w, 0.96f, 0.70f);  glVertex3f(-w, 0.96f, 0.70f);

    // Right side
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(w, 0.86f, 0.70f);  glVertex3f(w, 0.86f, 0.0f);
    glVertex3f(w, 1.20f, 0.0f);   glVertex3f(w, 0.96f, 0.70f);

    // Left side
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-w, 0.86f, 0.0f);  glVertex3f(-w, 0.86f, 0.70f);
    glVertex3f(-w, 0.96f, 0.70f); glVertex3f(-w, 1.20f, 0.0f);

    glEnd();
}

// ==================================================
// BUTTONS AND SWITCHES
// ==================================================

static void DrawButton(float x, float z, float size, float r, float g, float b)
{
    SetPanelColor(0.08f, 0.08f, 0.08f);   // socket
    DrawBoxAt(x, 0.01f, z, size + 0.05f, 0.02f, size + 0.05f);

    SetPanelColor(r, g, b);               // cap
    DrawBoxAt(x, 0.05f, z, size, 0.06f, size);
}

static void DrawSwitch(float x, float z, bool on)
{
    SetPanelColor(0.08f, 0.08f, 0.08f);
    DrawBoxAt(x, 0.015f, z, 0.12f, 0.03f, 0.20f);

    glPushMatrix();
    glTranslatef(x, 0.03f, z);
    glRotatef(on ? -30.0f : 30.0f, 1.0f, 0.0f, 0.0f);
    SetPanelColor(0.80f, 0.80f, 0.82f);
    DrawBoxAt(0.0f, 0.07f, 0.0f, 0.045f, 0.14f, 0.045f);
    glPopMatrix();
}

static void DrawDeckControls()
{
    glPushMatrix();

    // Move onto the middle of the slope; local Y becomes the slope normal
    glTranslatef(0.0f, 1.08f, 0.35f);
    glRotatef(18.92f, 1.0f, 0.0f, 0.0f);

    // Four switches on the left
    for (int i = 0; i < 4; i++)
        DrawSwitch(-1.15f + i * 0.22f, 0.0f, i % 2 == 0);

    // Two rows of small buttons in the middle
    for (int i = 0; i < 4; i++)
    {
        float bx = -0.18f + i * 0.20f;

        DrawButton(bx, -0.14f, 0.11f, 0.10f, 0.75f, 0.25f);
        DrawButton(bx, 0.10f, 0.11f, 0.15f, 0.45f, 0.90f);
    }

    // Large launch button on the right, on a yellow plate
    SetPanelColor(0.95f, 0.80f, 0.10f);
    DrawBoxAt(1.00f, 0.005f, 0.0f, 0.44f, 0.01f, 0.44f);
    DrawButton(1.00f, 0.0f, 0.24f, 0.85f, 0.08f, 0.05f);

    glPopMatrix();
}

// ==================================================
// SEVEN SEGMENT DISPLAY
// ==================================================

static void DrawSegment(
    float x,
    float y,
    float width,
    float height)
{
    glBegin(GL_QUADS);

    glVertex3f(x, y, 0.0f);
    glVertex3f(x + width, y, 0.0f);
    glVertex3f(x + width, y + height, 0.0f);
    glVertex3f(x, y + height, 0.0f);

    glEnd();
}

static void DrawDigit(int digit)
{
    const bool segments[10][7] =
    {
        {1,1,1,1,1,1,0}, // 0
        {0,1,1,0,0,0,0}, // 1
        {1,1,0,1,1,0,1}, // 2
        {1,1,1,1,0,0,1}, // 3
        {0,1,1,0,0,1,1}, // 4
        {1,0,1,1,0,1,1}, // 5
        {1,0,1,1,1,1,1}, // 6
        {1,1,1,0,0,0,0}, // 7
        {1,1,1,1,1,1,1}, // 8
        {1,1,1,1,0,1,1}  // 9
    };

    if (digit < 0 || digit > 9)
        return;

    const float w = 0.32f;
    const float h = 0.07f;

    // Top
    if (segments[digit][0])
        DrawSegment(-w / 2, 0.30f, w, h);

    // Top right
    if (segments[digit][1])
        DrawSegment(w / 2, 0.05f, h, 0.25f);

    // Bottom right
    if (segments[digit][2])
        DrawSegment(w / 2, -0.25f, h, 0.25f);

    // Bottom
    if (segments[digit][3])
        DrawSegment(-w / 2, -0.32f, w, h);

    // Bottom left
    if (segments[digit][4])
        DrawSegment(-w / 2 - h, -0.25f, h, 0.25f);

    // Top left
    if (segments[digit][5])
        DrawSegment(-w / 2 - h, 0.05f, h, 0.25f);

    // Middle
    if (segments[digit][6])
        DrawSegment(-w / 2, -0.01f, w, h);
}

static void DrawCountdownNumber(int number)
{
    glPushMatrix();

    // The digit 1 lights only its right side, so shift 1 and 10 to center them
    float shift = (number == 1 || number == 10) ? -0.195f : 0.0f;

    glTranslatef(shift, -0.025f, 0.0f);

    if (number >= 10)
    {
        glPushMatrix();

        glTranslatef(-0.27f, 0.0f, 0.0f);

        DrawDigit(number / 10);

        glPopMatrix();

        glPushMatrix();

        glTranslatef(0.27f, 0.0f, 0.0f);

        DrawDigit(number % 10);

        glPopMatrix();
    }
    else
    {
        DrawDigit(number);
    }

    glPopMatrix();
}

// ==================================================
// STATUS LETTERS
// ==================================================

static void DrawStatusLetter(char letter)
{
    bool s[7] = { false, false, false, false, false, false, false };

    switch (letter)
    {
    case 'R':
        s[1] = true;
        s[2] = true;
        s[4] = true;
        s[6] = true;
        break;

    case 'E':
        s[0] = true;
        s[3] = true;
        s[4] = true;
        s[5] = true;
        s[6] = true;
        break;

    case 'A':
        s[0] = true;
        s[1] = true;
        s[2] = true;
        s[4] = true;
        s[5] = true;
        s[6] = true;
        break;

    case 'D':
        s[1] = true;
        s[2] = true;
        s[3] = true;
        s[4] = true;
        s[6] = true;
        break;

    case 'Y':
        s[1] = true;
        s[2] = true;
        s[3] = true;
        s[5] = true;
        s[6] = true;
        break;

    case 'L':
        s[3] = true;
        s[4] = true;
        s[5] = true;
        break;

    case 'U':
        s[1] = true;
        s[2] = true;
        s[3] = true;
        s[4] = true;
        s[5] = true;
        break;

    case 'N':
        s[2] = true;
        s[4] = true;
        s[6] = true;
        break;

    case 'C':
        s[0] = true;
        s[3] = true;
        s[4] = true;
        s[5] = true;
        break;

    case 'H':
        s[1] = true;
        s[2] = true;
        s[4] = true;
        s[5] = true;
        s[6] = true;
        break;

    case 'F':
        s[0] = true;
        s[4] = true;
        s[5] = true;
        s[6] = true;
        break;

    case 'I':
        s[1] = true;
        s[2] = true;
        break;

    case 'G':
        s[0] = true;
        s[2] = true;
        s[3] = true;
        s[4] = true;
        s[5] = true;
        s[6] = true;
        break;
    }

    const float w = 0.12f;
    const float h = 0.025f;

    if (s[0]) DrawSegment(-w / 2, 0.10f, w, h);
    if (s[1]) DrawSegment(w / 2, 0.025f, h, 0.075f);
    if (s[2]) DrawSegment(w / 2, -0.075f, h, 0.075f);
    if (s[3]) DrawSegment(-w / 2, -0.10f, w, h);
    if (s[4]) DrawSegment(-w / 2 - h, -0.075f, h, 0.075f);
    if (s[5]) DrawSegment(-w / 2 - h, 0.025f, h, 0.075f);
    if (s[6]) DrawSegment(-w / 2, -0.012f, w, h);
}

static void DrawStatusWord(const char* word)
{
    int length = 0;

    while (word[length] != '\0')
        length++;

    const float spacing = 0.15f;

    float startX = -((length - 1) * spacing) / 2.0f;

    for (int i = 0; i < length; i++)
    {
        glPushMatrix();

        glTranslatef(startX + i * spacing, 0.0f, 0.0f);

        DrawStatusLetter(word[i]);

        glPopMatrix();
    }
}

// ==================================================
// SCREENS
// ==================================================

static const float SCREEN_W = 1.05f;
static const float SCREEN_H = 1.15f;

// Black screen background and a raised frame made of four bars
static void DrawScreenFrame()
{
    const float border = 0.05f;

    SetPanelColor(0.02f, 0.02f, 0.02f);
    DrawBoxAt(0.0f, 0.0f, 0.005f, SCREEN_W, SCREEN_H, 0.01f);

    SetPanelColor(0.70f, 0.72f, 0.75f);
    DrawBoxAt(0.0f, (SCREEN_H + border) / 2.0f, 0.03f, SCREEN_W + 2 * border, border, 0.06f);
    DrawBoxAt(0.0f, -(SCREEN_H + border) / 2.0f, 0.03f, SCREEN_W + 2 * border, border, 0.06f);
    DrawBoxAt(-(SCREEN_W + border) / 2.0f, 0.0f, 0.03f, border, SCREEN_H, 0.06f);
    DrawBoxAt((SCREEN_W + border) / 2.0f, 0.0f, 0.03f, border, SCREEN_H, 0.06f);
}

static void DrawCountdownScreen(int countdown)
{
    glPushMatrix();
    glTranslatef(-0.65f, 1.85f, 0.0f);

    DrawScreenFrame();

    // Digits are "self lit": draw them without lighting or texture
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.0f, 1.0f, 0.2f);

    glTranslatef(0.0f, 0.0f, 0.025f);
    DrawCountdownNumber(countdown);

    glPopAttrib();
    glPopMatrix();
}

// Five lights: green = done, blinking yellow = current, gray = not yet
static void DrawStageLights(int current, bool blinkOn)
{
    for (int i = 0; i < 5; i++)
    {
        float lx = -0.32f + i * 0.16f;

        if (i < current)
            glColor3f(0.1f, 0.9f, 0.3f);
        else if (i == current && blinkOn)
            glColor3f(1.0f, 0.85f, 0.1f);
        else
            glColor3f(0.22f, 0.24f, 0.28f);

        DrawSegment(lx - 0.05f, -0.50f, 0.10f, 0.10f);
    }
}

static void DrawStatusScreen(int texture, int current, bool blinkOn)
{
    const float hw = 0.50f;
    const float bottom = -0.34f;    // the strip below is for the lights
    const float top = 0.56f;

    glPushMatrix();
    glTranslatef(0.65f, 1.85f, 0.0f);

    DrawScreenFrame();

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);

    // Status image (skipped if its file failed to load)
    if (texture > 0)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture);

        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-hw, bottom, 0.025f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(hw, bottom, 0.025f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(hw, top, 0.025f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-hw, top, 0.025f);
        glEnd();
    }

    glDisable(GL_TEXTURE_2D);

    glTranslatef(0.0f, 0.0f, 0.025f);
    DrawStageLights(current, blinkOn);

    glPopAttrib();
    glPopMatrix();
}

// ==================================================
// ROCKET CONTROL PANEL
// ==================================================

void RocketControlPanel::init()
{
    countdown = 10;
    timer = 0.0f;

    countingDown = false;
    flying = false;

    const char* files[5] =
    {
        "textures/status_ready.bmp",
        "textures/status_countdown.bmp",
        "textures/status_ignition.bmp",
        "textures/status_launch.bmp",
        "textures/status_flight.bmp"
    };

    for (int i = 0; i < 5; i++)
        statusTextures[i] = LoadTexture(files[i]);
}

void RocketControlPanel::setRocketPhase(LaunchPhase phase)
{
    rocketPhase = phase;
}

// The rocket's phase wins; before ignition the countdown decides
LaunchPhase RocketControlPanel::status() const
{
    if (rocketPhase != PHASE_READY)
        return rocketPhase;

    if (countingDown || countdown == 0)
        return PHASE_COUNTDOWN;

    return PHASE_READY;
}

void RocketControlPanel::update(float dt)
{
    blinkTime += dt;

    if (!countingDown)
        return;

    timer += dt;

    while (timer >= 1.0f && countdown > 0)
    {
        timer -= 1.0f;
        countdown--;

        if (countdown > 0)
            PlaySoundA("sounds/beep.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    }

    if (countdown == 0)
    {
        countingDown = false;
    }
}

void RocketControlPanel::reset()
{
    rocketPhase = PHASE_READY;
    countdown = 10;
    timer = 0.0f;
    countingDown = false;
    flying = false;
}

void RocketControlPanel::startCountdown()
{
    // Ignore repeated presses; after reaching 0, reset() is needed first
    if (countingDown || countdown == 0)
        return;
    PlaySoundA("sounds/beep.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    countdown = 10;
    timer = 0.0f;

    countingDown = true;
    flying = false;
}

void RocketControlPanel::setFlying()
{
    countingDown = false;
    flying = true;
}

void RocketControlPanel::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);
    glScalef(CONTROL_PANEL_SCALE, CONTROL_PANEL_SCALE, CONTROL_PANEL_SCALE);

    DrawDesk();
    DrawControlPanelBody();
    DrawControlDeck();
    DrawDeckControls();
    DrawCountdownScreen(countdown);
    int current = status();
    bool blinkOn = ((int)(blinkTime * 4.0f) % 2) == 0;
    DrawStatusScreen(statusTextures[current], current, blinkOn);

    glPopMatrix();
    glPopAttrib();
}

void RocketControlPanel::drawShadow() const
{
    // Same as sunDirection in Environment.cpp (w = 0: directional)
    const M3DVector4f sunDirection = { 0.3f, 1.0f, 0.5f, 0.0f };

    // 1. Three points on the receiving plane (normal points up)
    M3DVector3f p1 = { 0.0f, 0.0f, 1.0f };
    M3DVector3f p2 = { 1.0f, 0.0f, 0.0f };
    M3DVector3f p3 = { 0.0f, 0.0f, 0.0f };

    // 2. Plane equation, then the shadow matrix
    M3DVector4f planeEq;
    M3DMatrix44f shadowMat;
    m3dGetPlaneEquation(planeEq, p1, p2, p3);
    m3dMakePlanarShadowMatrix(shadowMat, planeEq, sunDirection);

    // 3. Soft shadow, without depth test, lighting or texture
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
                 GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    // Black stays black even if a model turns its texture back on
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // Transparent black: the last number is the darkness (0 to 1)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.4f);

    // Stencil: darken each pixel only once, even where parts overlap
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_EQUAL, 0, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_INCR);

    // 4. Flatten everything drawn next onto the plane
    glPushMatrix();
    glMultMatrixf(shadowMat);
    drawingShadow = true;

    // Same transformations as draw()
    glTranslatef(x, y, z);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);
    glScalef(CONTROL_PANEL_SCALE, CONTROL_PANEL_SCALE, CONTROL_PANEL_SCALE);

    DrawDesk();
    DrawControlPanelBody();
    DrawControlDeck();
    DrawDeckControls();

    // Screen frames only: digits and images lie inside their outline
    for (int side = -1; side <= 1; side += 2)
    {
        glPushMatrix();
        glTranslatef(side * 0.65f, 1.85f, 0.0f);
        DrawScreenFrame();
        glPopMatrix();
    }

    drawingShadow = false;
    glPopMatrix();
    glPopAttrib();
}

// ==================================================
// COLLISION (same dimensions as the drawing code above)
// ==================================================

void RocketControlPanel::getColliders(std::vector<Collider>& out) const
{
    float a = rotationY * 3.14159265f / 180.0f;
    float c = cosf(a);
    float s = sinf(a);

    // A box given in the station's local coordinates
    auto box = [&](float lx, float ly, float lz, float w, float h, float d)
    {
        lx *= CONTROL_PANEL_SCALE;
        ly *= CONTROL_PANEL_SCALE;
        lz *= CONTROL_PANEL_SCALE;
        Vec3 center = { x + c * lx + s * lz, y + ly, z - s * lx + c * lz };
        out.push_back(MakeBox(center, rotationY, w * CONTROL_PANEL_SCALE, h * CONTROL_PANEL_SCALE, d * CONTROL_PANEL_SCALE));
    };

    box(0.0f, 0.78f, 0.0f, 4.0f, 0.16f, 1.8f);          // tabletop

    for (int i = -1; i <= 1; i += 2)                     // four legs
        for (int k = -1; k <= 1; k += 2)
            box(i * 1.75f, 0.39f, k * 0.72f, 0.18f, 0.78f, 0.18f);

    box(0.0f, 1.68f, -0.35f, 2.8f, 1.64f, 0.70f);       // back cabinet
    box(0.0f, 2.53f, -0.35f, 2.9f, 0.06f, 0.76f);       // top trim
    box(-0.65f, 1.85f, 0.03f, 1.15f, 1.25f, 0.06f);     // countdown screen
    box(0.65f, 1.85f, 0.03f, 1.15f, 1.25f, 0.06f);      // status screen

    // Sloped control deck: side view (local z, height) extruded along local x
    const Point2 wedge[] = {
        { 0.0f, 1.204f }, { 0.98f, 1.204f }, { 0.98f, 1.344f }, { 0.0f, 1.68f } };

    Vec3 origin = { x, y, z };
    out.push_back(MakePrism(origin, rotationY - 90.0f, wedge, 4, 1.96f));
}