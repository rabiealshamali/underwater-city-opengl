#pragma once
#include <windows.h>
#include <GL/gl.h>

class Furniture                      // «·’‰› «·√»
{
public:
    virtual ~Furniture() {}

    void draw(float x, float y, float z, float angle) const
    {
        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(angle, 0, 1, 0);
        build();                     // ﬂ· «»‰ Ì—”„ ‘ﬂ·Â
        glPopMatrix();
    }

protected:
    virtual void build() const = 0;

    // ’‰œÊﬁ „—ﬂ“ ﬁ«⁄œ Â (x,y,z) Ê√»⁄«œÂ ⁄—÷ Ê«— ›«⁄ Ê⁄„ﬁ
    static void box(float x, float y, float z, float w, float h, float d)
    {
        float a = x - w / 2, b = x + w / 2, c = y, e = y + h;
        float f = z - d / 2, g = z + d / 2;

        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);         // √„«„
        glTexCoord2f(0, 0); glVertex3f(a, c, g);  glTexCoord2f(w, 0); glVertex3f(b, c, g);
        glTexCoord2f(w, h); glVertex3f(b, e, g);  glTexCoord2f(0, h); glVertex3f(a, e, g);
        glNormal3f(0, 0, -1);        // Œ·›
        glTexCoord2f(0, 0); glVertex3f(b, c, f);  glTexCoord2f(w, 0); glVertex3f(a, c, f);
        glTexCoord2f(w, h); glVertex3f(a, e, f);  glTexCoord2f(0, h); glVertex3f(b, e, f);
        glNormal3f(1, 0, 0);         // Ì„Ì‰
        glTexCoord2f(0, 0); glVertex3f(b, c, g);  glTexCoord2f(d, 0); glVertex3f(b, c, f);
        glTexCoord2f(d, h); glVertex3f(b, e, f);  glTexCoord2f(0, h); glVertex3f(b, e, g);
        glNormal3f(-1, 0, 0);        // Ì”«—
        glTexCoord2f(0, 0); glVertex3f(a, c, f);  glTexCoord2f(d, 0); glVertex3f(a, c, g);
        glTexCoord2f(d, h); glVertex3f(a, e, g);  glTexCoord2f(0, h); glVertex3f(a, e, f);
        glNormal3f(0, 1, 0);         // √⁄·Ï
        glTexCoord2f(0, 0); glVertex3f(a, e, g);  glTexCoord2f(w, 0); glVertex3f(b, e, g);
        glTexCoord2f(w, d); glVertex3f(b, e, f);  glTexCoord2f(0, d); glVertex3f(a, e, f);
        glNormal3f(0, -1, 0);        // √”›·
        glTexCoord2f(0, 0); glVertex3f(a, c, f);  glTexCoord2f(w, 0); glVertex3f(b, c, f);
        glTexCoord2f(w, d); glVertex3f(b, c, g);  glTexCoord2f(0, d); glVertex3f(a, c, g);
        glEnd();
    }

    static void legs(float dx, float dz, float height)
    {
        for (int i = -1; i <= 1; i += 2)
            for (int j = -1; j <= 1; j += 2)
                box(i * dx, 0, j * dz, 0.08f, height, 0.08f);
    }
};

class Table : public Furniture
{
protected:
    void build() const override
    {
        legs(0.42f, 0.25f, 0.65f);
        box(0, 0.65f, 0, 1.0f, 0.08f, 0.65f);       // «·”ÿÕ
    }
};

class Chair : public Furniture
{
protected:
    void build() const override
    {
        legs(0.22f, 0.22f, 0.42f);
        box(0, 0.42f, 0, 0.55f, 0.08f, 0.55f);      // «·„ﬁ⁄œ
        box(0, 0.50f, -0.24f, 0.55f, 0.6f, 0.07f);  // «·ŸÂ—
    }
};