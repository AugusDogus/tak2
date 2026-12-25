// Effects that move the glyphs of a text after the layout: a twirl and an arc.
#define OWNS_802D8A88
#include "game/functions.h"
#include "game/text.h"
#include "math/geom.h"

static inline float X(const Vec2f& v) { return v.x; }
static inline float Y(const Vec2f& v) { return v.y; }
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

// TwirlTextEffect::Apply. Shifts every corner, twice as strongly up and down as sideways. The shift grows with the
// distance from the centre and with the height above or below it; its direction turns with the angle around the centre
// and with the horizontal position.
extern "C" void TwirlTextEffect__Apply(TwirlTextEffect* self, float left, float right, float top, float bottom, int n, TextGlyph* glyphs) {
    float w = right - left;
    float h = bottom - top;
    float radius = sqrtf(w * w + h * h) * 0.5f;
    float cx = w * self->centerX + left;
    float cy = h * self->centerY + top;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 4; j++) {
            float dx = glyphs[i].corners[j].x - cx;
            float dy = glyphs[i].corners[j].y - cy;
            float r = sqrtf(dx * dx + dy * dy) / radius;
            float angle = Atan2N(dy, dx);
            float t = dx / w;
            float shiftX = r * cosf(angle + Rad(t) * self->turns + Rad(self->phase)) * dy / h;
            float scaleX = self->amount * 25.0f;
            float x = cx + dx - shiftX * scaleX;
            float shiftY = r * sinf(angle + Rad(t) * self->turns + Rad(self->phase)) * dy / h;
            float scaleY = self->amount * 50.0f;
            float y = cy + dy - shiftY * scaleY;
            glyphs[i].corners[j].x = x;
            glyphs[i].corners[j].y = y;
        }
    }
}

// ArcTextEffect::Apply. Puts the glyphs on an arc around the middle of the bottom edge: each is 3 degrees wide, one
// every 3.2 degrees, whatever the width of the character.
extern "C" void ArcTextEffect__Apply(ArcTextEffect* self, float left, float right, float top, float bottom, int n, TextGlyph* glyphs) {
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
        m.SetRotZ(Rad(self->startAngle + angle));
        dir = arm * m;
        Vec2f inner, outer;
        inner.Set(self->innerRadius * dir.x + X(center), self->innerRadius * dir.y + Y(center));
        outer.Set(self->outerRadius * dir.x + X(center), self->outerRadius * dir.y + Y(center));
        glyphs[i].corners[0].x = inner.x;
        glyphs[i].corners[0].y = inner.y;
        glyphs[i].corners[3].x = outer.x;
        glyphs[i].corners[3].y = outer.y;
        angle += 3.0f;
        m.SetRotZ(Rad(self->startAngle + angle));
        dir = arm * m;
        inner.Set(self->innerRadius * dir.x + X(center), self->innerRadius * dir.y + Y(center));
        outer.Set(self->outerRadius * dir.x + X(center), self->outerRadius * dir.y + Y(center));
        glyphs[i].corners[1].x = inner.x;
        glyphs[i].corners[1].y = inner.y;
        glyphs[i].corners[2].x = outer.x;
        glyphs[i].corners[2].y = outer.y;
    }
}
