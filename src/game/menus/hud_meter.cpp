// HudMeter, the health bar of an enemy on the screen: construction and destruction.
#define OWNS_80060A38
#include "game/functions.h"
#include "game/menu.h"

HudMeter::HudMeter()
{
    x = 0.0f;
    y = 0.0f;
    width = 128.0f;
    height = 32.0f;
    scaleX = 1.0f;
    scaleY = 1.0f;
    u0 = 0.0859375f;                // 11 and 117 of 128 texels
    u1 = 0.9140625f;
    flip = 0;
    shown = 0.0f;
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
