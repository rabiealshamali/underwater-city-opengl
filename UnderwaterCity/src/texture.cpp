
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <../include/gl.h>
#include <../include/glu.h>
#include "../include/texture.h"

int num_texture = -1;

int LoadTexture(const char* filename, int alpha)
{
    FILE* file;
    BITMAPFILEHEADER fileheader;
    BITMAPINFOHEADER infoheader;

    unsigned char* textureData;
    unsigned char* rowData;

    int width, height;
    int rowSize;
    int x, y;
    int targetY;

    GLuint textureID;

    file = fopen(filename, "rb");

    if (file == NULL)
        return -1;

    // Read BMP file header
    if (fread(&fileheader, sizeof(fileheader), 1, file) != 1)
    {
        fclose(file);
        return -1;
    }

    // Check BMP signature
    if (fileheader.bfType != 0x4D42)
    {
        fclose(file);
        return -1;
    }

    // Read BMP information header
    if (fread(&infoheader, sizeof(infoheader), 1, file) != 1)
    {
        fclose(file);
        return -1;
    }

    // Support only 24-bit uncompressed BMP
    if (infoheader.biBitCount != 24 ||
        infoheader.biCompression != BI_RGB ||
        infoheader.biWidth <= 0 ||
        infoheader.biHeight == 0)
    {
        fclose(file);
        return -1;
    }

    width = infoheader.biWidth;
    height = abs(infoheader.biHeight);

    // BMP rows are padded to a multiple of 4 bytes
    rowSize = (width * 3 + 3) & (~3);

    textureData = (unsigned char*)malloc(
        (size_t)width * height * 4
    );

    rowData = (unsigned char*)malloc(rowSize);

    if (textureData == NULL || rowData == NULL)
    {
        free(textureData);
        free(rowData);
        fclose(file);
        return -1;
    }

    // Go to the actual pixel data
    fseek(file, fileheader.bfOffBits, SEEK_SET);

    for (y = 0; y < height; y++)
    {
        if (fread(rowData, rowSize, 1, file) != 1)
        {
            free(textureData);
            free(rowData);
            fclose(file);
            return -1;
        }

        // BMP can be bottom-up or top-down
        if (infoheader.biHeight > 0)
            targetY = y;
        else
            targetY = height - 1 - y;

        for (x = 0; x < width; x++)
        {
            int source = x * 3;

            int destination =
                (targetY * width + x) * 4;

            // BMP stores colors as BGR
            textureData[destination + 0] = rowData[source + 2];
            textureData[destination + 1] = rowData[source + 1];
            textureData[destination + 2] = rowData[source + 0];
            textureData[destination + 3] = (unsigned char)alpha;
        }
    }

    fclose(file);
    free(rowData);

    // Generate a valid OpenGL texture ID
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // Display the original image colors
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        textureData
    );

    free(textureData);

    num_texture++;

    return (int)textureID;
}
