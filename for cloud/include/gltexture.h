
#ifndef GLTEXTURE_H
#define GLTEXTURE_H

#include <windows.h>
#include <GL/gl.h>

class GLTexture
{
public:
    GLuint textureID;

    GLTexture();

    void Load(const char* filename);
    void LoadBMP(const char* filename);
    void Use();
};

#endif
