#include "port/types.h"
struct Game { char pad[0x3fc]; F32 fadeA; F32 pad400; F32 fadeB; void SetScale(float s) { fadeB = s; fadeA = s; } };
extern "C" {
extern GP(Game) gWorld;
int ts_PopInt(void*, void*);
}
// Frame clock: SetMode undoes the scaling of the old mode, then enters the new one.
struct Fade {
    char pad[0x28]; F32 level; char pad2c[0x3c - 0x2c]; S32 mode; S32 steps;
    void SetMode(int m, int n = 0)
    {
        switch (mode) {
        case 0: level = 0.017f; break;
        case 1: for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        case 2: for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        }
        switch (m) {
        case 3: mode = 3; break;
        case 0: mode = 0; level = 0.0f; break;
        case 1: { mode = 1; int k = steps = n; for (int i = 0; i < k; i++) level = level * 0.5f; break; }
        case 2: { mode = 2; int k = steps = n; for (int i = 0; i < k; i++) level = level * 2.0f; break; }
        }
    }
};
extern "C" Fade gTime;

// Script (level): slow motion. Levels 1..4 halve the time step 4..1 times (scale 1/16..1/2);
// anything else restores normal speed.
extern "C" void SetGameTimerSpeed(char* a, void* b)
{
    int n = ts_PopInt(a, b);
    if (gTime.mode == 0) return;
    switch (n) {
    case 1:
        gTime.SetMode(1, 4);
        gWorld->SetScale(0.0625f);
        break;
    case 2:
        gTime.SetMode(1, 3);
        gWorld->SetScale(0.125f);
        break;
    case 3:
        gTime.SetMode(1, 2);
        gWorld->SetScale(0.25f);
        break;
    case 4:
        gTime.SetMode(1, 1);
        gWorld->SetScale(0.5f);
        break;
    default:
        gTime.SetMode(3);
        gWorld->SetScale(1.0f);
        break;
    }
}
