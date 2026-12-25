// Effects that move the glyphs of a text after the layout: a twirl and an arc.
#include "game/functions.h"
#include "game/text.h"
#include "math/geom.h"

static inline void SetY(Vec2f& v, float y) { v.y = y; }

// With animate the centre swings sideways between the left and the right edge, in a loop of two seconds after the
// first half second.
TwirlTextEffect::TwirlTextEffect(float centerX, float centerY, float amount, float turns, float phase, int animate) {
    this->centerX = centerX;
    this->centerY = centerY;
    this->amount = amount;
    this->turns = turns;
    this->phase = phase;
    if (animate) {
        anim.SetTarget(&this->centerX);
        anim.SetKey(0.0f, 0.5f);
        anim.SetKey(0.5f, 1.0f);
        anim.SetKey(1.5f, 0.0f);
        anim.SetKey(2.5f, 1.0f);
        anim.SetLoopStart(0.5f);
        anim.SetSmooth(1);
        anim.Restart(1);
    }
}

// Shifts every corner, twice as strongly up and down as sideways. The shift grows with the
// distance from the centre and with the height above or below it; its direction turns with the angle around the centre
// and with the horizontal position.
void TwirlTextEffect::Apply(float left, float right, float top, float bottom, int n, TextGlyph* glyphs) {
    float w = right - left;
    float h = bottom - top;
    float radius = sqrtf(w * w + h * h) * 0.5f;
    float cx = w * centerX + left;
    float cy = h * centerY + top;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 4; j++) {
            float dx = glyphs[i].corners[j].x - cx;
            float dy = glyphs[i].corners[j].y - cy;
            float r = sqrtf(dx * dx + dy * dy) / radius;
            float angle = Atan2N(dy, dx);
            float t = dx / w;
            float shiftX = r * cosf(angle + Rad(t) * turns + Rad(phase)) * dy / h;
            float scaleX = amount * 25.0f;
            float x = cx + dx - shiftX * scaleX;
            float shiftY = r * sinf(angle + Rad(t) * turns + Rad(phase)) * dy / h;
            float scaleY = amount * 50.0f;
            float y = cy + dy - shiftY * scaleY;
            glyphs[i].corners[j].x = x;
            glyphs[i].corners[j].y = y;
        }
    }
}

// Not in the game: its linker dropped it, as nothing calls it, but kept the 180 and the vtable. The code is a guess.
extern "C" ArcTextEffect* ArcTextEffect__Dropped(float bottomRadius, float topRadius)
{
    ArcTextEffect* effect = new ArcTextEffect;
    effect->bottomRadius = bottomRadius;
    effect->topRadius = topRadius;
    effect->startAngle = 180.0f;
    return effect;
}

// Puts the glyphs on an arc around the middle of the bottom edge: each is 3 degrees wide, one
// every 3.2 degrees, whatever the width of the character.
void ArcTextEffect::Apply(float left, float right, float top, float bottom, int n, TextGlyph* glyphs) {
    Vec3f arm(0.0f, 0.0f, 0.0f);
    arm.Set(-1.0f, 0.0f, 0.0f);
    Vec2f center;
    SetY(center, 0.0f);
    center.x = (right - left) * 0.5f + left;
    SetY(center, bottom);
    for (int i = 0; i < n; i++) {
        float angle = (float)i * 3.2f;
        Vec3f dir;
        Mtx33 m;
        m.SetRotZ(Rad(startAngle + angle));
        dir = arm * m;
        Vec2f topEdge, bottomEdge;
        topEdge.Set(topRadius * dir.x + X(center), topRadius * dir.y + Y(center));
        bottomEdge.Set(bottomRadius * dir.x + X(center), bottomRadius * dir.y + Y(center));
        glyphs[i].corners[0].x = topEdge.x;
        glyphs[i].corners[0].y = topEdge.y;
        glyphs[i].corners[3].x = bottomEdge.x;
        glyphs[i].corners[3].y = bottomEdge.y;
        angle += 3.0f;
        m.SetRotZ(Rad(startAngle + angle));
        dir = arm * m;
        topEdge.Set(topRadius * dir.x + X(center), topRadius * dir.y + Y(center));
        bottomEdge.Set(bottomRadius * dir.x + X(center), bottomRadius * dir.y + Y(center));
        glyphs[i].corners[1].x = topEdge.x;
        glyphs[i].corners[1].y = topEdge.y;
        glyphs[i].corners[2].x = bottomEdge.x;
        glyphs[i].corners[2].y = bottomEdge.y;
    }
}
