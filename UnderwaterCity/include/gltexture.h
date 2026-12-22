#ifndef __TEXTURE_H__
#define __TEXTURE_H__

#include <windows.h>
#include <gl.h>
#include <glu.h>
#include <glaux.h>
#include <stdio.h>

// ==================== LoadTexture ====================
// تحميل صورة BMP وتحويلها إلى Texture ID في OpenGL
// filename : اسم ملف الصورة (مثل "floor.bmp")
// alpha    : قيمة الشفافية المطلوبة (255 = بدون شفافية)

int LoadTexture(const char* filename, int alpha)
{
    AUX_RGBImageRec* TextureImage = NULL;

    // تحميل الصورة من الملف
    TextureImage = auxDIBImageLoad(filename);

    if (TextureImage == NULL)
    {
        MessageBox(NULL, "Texture Load Failed", "ERROR", MB_OK);
        return -1;
    }

    GLuint textureID = 0;

    // توليد معرف جديد للـ Texture
    glGenTextures(1, &textureID);

    // ربط الـ Texture الحالي
    glBindTexture(GL_TEXTURE_2D, textureID);

    // إعداد طريقة التكرار (Repeat) على المحورين
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // إعداد طريقة الفلترة (Linear) — تعطي نتيجة ناعمة
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // بناء الـ Texture من بيانات الصورة
    // GL_RGB    : تنسيق البكسل
    // width/height : أبعاد الصورة
    // GL_RGB    : تنسيق البيانات الداخلي
    // GL_UNSIGNED_BYTE : نوع كل قناة
    // data      : مؤشر بيانات الصورة
    glTexImage2D(GL_TEXTURE_2D, 0,
        3,                            // عدد القنوات (RGB)
        TextureImage->sizeX,
        TextureImage->sizeY,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        TextureImage->data);

    // تحرير الذاكرة
    if (TextureImage->data)
        free(TextureImage->data);

    free(TextureImage);

    return textureID;
}

#endif