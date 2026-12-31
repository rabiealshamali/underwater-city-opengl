#pragma once

#include "SceneObject.h"
#include "Model_3DS.h"

// Underwater amusement park (left of the Z road) and coral fields (right of it).
class EntertainmentArea : public SceneObject
{
public:
    EntertainmentArea();

    void init() override;
    void update(float dt) override;
    void draw() const override;
    //void drawTransparent() const override;   // bubbles

private:
    enum ModelId
    {
        ARCH, MERRY, SWING, BENCH, LAMP,
        BRANCH1, BRANCH2, FAN, BRAIN, PLANT1, PLANT2,
        ROCK1, ROCK2, MUSHROOM, JELLY,
        MODEL_COUNT
    };

    // Model_3DS::Draw() is not const, so the models are mutable.
    mutable Model_3DS models[MODEL_COUNT];
    float time;

    void place(ModelId id, float x, float z, float angle = 0.0f, float size = 1.0f) const;
    void drawPaths() const;
    void drawAmusement() const;
    void drawCoralFields() const;
};
