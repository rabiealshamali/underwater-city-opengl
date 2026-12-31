
#include <windows.h>
#include <GL/gl.h>

#include "../include/Fish.h"
//( Úãí ÓãÚæ åæä ÍÇæá ÇäÊ ÊÍØÊ ãÊÛíÑÇÊ ãÔÇä ãßÇä ÇáÓãßÉ  æÇáÍÌã æåíß ÔÛáÇÊ ÇÍÓä ãÔÇä äÕíÑ äÊÚãá ãÚÇåÇ ( ÇŞÊÑÇÍ
void Fish::init()
{
    char modelPath[] = "models/Fish/underwater_fish.3ds";

    model.Load(modelPath);
}

void Fish::draw() const
{
    glPushMatrix();

    // Position the fish above the sea floor
    glTranslatef(0.0f, 4.0f, 0.0f);

    // Keep the original model size for the first test
    glScalef(1.0f, 1.0f, 1.0f);

    const_cast<Model_3DS&>(model).Draw();

    glPopMatrix();
}
