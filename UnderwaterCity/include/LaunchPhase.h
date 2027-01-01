#pragma once

// Shared by the rocket and the control panel
enum LaunchPhase
{
    PHASE_READY = 0,
    PHASE_COUNTDOWN,
    PHASE_IGNITION,     // flame on, still on the pad
    PHASE_LAUNCH,       // climbing past the platform
    PHASE_FLIGHT        // above the platform, on the sine path
};
