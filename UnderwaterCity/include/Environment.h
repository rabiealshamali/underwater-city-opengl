#pragma once

#pragma once

class Environment
{
public:
    // Initialize global lighting and underwater fog.
    static void init();

    // Update the light position every frame.
    static void updateLighting();
};
