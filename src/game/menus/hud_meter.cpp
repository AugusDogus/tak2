// HudMeter, the health bar of an enemy on the screen: construction and destruction.
#include "game/functions.h"
#include "game/menu.h"

// Not in the game: its linker dropped these three, as nothing calls them, but kept their constants. The code is a guess.
float HudMeter__Dropped1(HudMeter*, unsigned int part) { return (float)part * 100.0f; }
float HudMeter__Dropped2(HudMeter* self) { return self->value * 100.0f; }
float HudMeter__Dropped3(HudMeter* self) { return self->layout.shown * 100.0f; }

HudMeter::HudMeter()
{
    layout.x = 0.0f;
    layout.y = 0.0f;
    layout.width = 128.0f;
    layout.height = 32.0f;
    layout.scaleX = 1.0f;
    layout.scaleY = 1.0f;
    layout.u0 = 0.0859375f;         // 11 and 117 of 128 texels
    layout.u1 = 0.9140625f;
    layout.flip = 0;
    layout.shown = 0.0f;
    value = 0.0f;
    fill = 0;
    frame = 0;
    marker = 0;
}

HudMeter::~HudMeter()
{
    EffectHandle__Release((int)fill);
    EffectHandle__Release((int)frame);
    EffectHandle__Release((int)marker);
    fill = 0;
    frame = 0;
    marker = 0;
}
