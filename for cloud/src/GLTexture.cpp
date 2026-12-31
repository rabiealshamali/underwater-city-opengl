
#include "../include/GLTexture.h"

#include <stdio.h>
#include <stdlib.h>

GLTexture::GLTexture()
{
    textureID = 0;
}

void GLTexture::Load(const char* filename)
{
    if (filename == NULL)
        return;

    FILE* file = fopen(filename, "rb");

    if (file == NULL)
    {
        OutputDebugStringA("GLTexture: Cannot open BMP file.\n");
        return;
    }

    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;

    // Read BMP file header
    if (fread(&fileHeader, sizeof(fileHeader), 1, file) != 1)
    {
        fclose(file);
        return;
    }

    // Check BMP signature
    if (fileHeader.bfType != 0x4D42)
    {
        fclose(file);
        return;
    }

    // Read BMP information header
    if (fread(&infoHeader, sizeof(infoHeader), 1, file) != 1)
    {
        fclose(file);
        return;
    }

    // Support 24-bit uncompressed BMP only
    if (infoHeader.biBitCount != 24 ||
        infoHeader.biCompression != BI_RGB ||
        infoHeader.biWidth <= 0 ||
        infoHeader.biHeight == 0 ||
        infoHeader.biPlanes != 1)
    {
        fclose(file);
        OutputDebugStringA("GLTexture: Unsupported BMP format.\n");
        return;
    }

    int width = infoHeader.biWidth;
    int height = abs(infoHeader.biHeight);

    // Calculate BMP row size (including padding)
    int rowSize = (width * 3 + 3) & (~3);

    unsigned char* imageData =
        (unsigned char*)malloc((size_t)width * height * 3);

    unsigned char* rowData =
        (unsigned char*)malloc(rowSize);

    if (imageData == NULL || rowData == NULL)
    {
        free(imageData);
        free(rowData);
        fclose(file);
        return;
    }

    // Move to pixel data
    fseek(file, fileHeader.bfOffBits, SEEK_SET);

    for (int y = 0; y < height; y++)
    {
        if (fread(rowData, rowSize, 1, file) != 1)
        {
            free(imageData);
            free(rowData);
            fclose(file);
            return;
        }

        // Handle bottom-up and top-down BMP images
        int targetY;

        if (infoHeader.biHeight > 0)
            targetY = y;
        else
            targetY = height - 1 - y;

        for (int x = 0; x < width; x++)
        {
            int source = x * 3;
            int destination = (targetY * width + x) * 3;

            // Convert BGR to RGB
            imageData[destination + 0] = rowData[source + 2];
            imageData[destination + 1] = rowData[source + 1];
            imageData[destination + 2] = rowData[source + 0];
        }
    }

    fclose(file);
    free(rowData);

    // Create OpenGL texture
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // Upload image to OpenGL
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        width,
        height,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        imageData
    );

    free(imageData);
}

void GLTexture::LoadBMP(const char* filename)
{
    Load(filename);
}

void GLTexture::Use()
{
    if (textureID != 0)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textureID);
    }
}
