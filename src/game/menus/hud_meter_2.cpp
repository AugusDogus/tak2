// The health bar of an enemy: the corners of its three quads, their creation and the bar that follows the value.
#include "game/functions.h"
#include "game/effect.h"
#include "game/menu.h"

// Images in meters.dbl.
enum { kMeterFrameImage = 0x1A, kMeterFillImage = 0x1B };

enum { kMeterQuadFlags = kQuadWhite | kQuadTintAlpha };

// The layout uses pixels of a 512 x 448 screen, the quads parts of the screen.
#define PIXEL_WIDTH (1.0f / 512.0f)
#define PIXEL_HEIGHT (1.0f / 448.0f)

extern "C" {
// Corners and texture coordinates of the fill. It ends at the texture coordinate that belongs to the shown value.
void HudMeter__GetFillQuad(HudMeter* self, HudMeterLayout* m, Vec3f* corners, Vec2f* uv) {
    float first = m->u0;
    float last = m->u1;
    float end = m->shown * (last - first) + first;
    if (end < first) end = first;
    else if (end > last) end = last;
    float width = m->width * end;
    float height = 16.0f;
    float left = m->x;
    float right = (m->flip ? -width : width) * m->scaleX + left;
    float top = height * 0.5f + m->y;
    float bottom = height * m->scaleY + top;
    left *= PIXEL_WIDTH;
    right *= PIXEL_WIDTH;
    top *= PIXEL_HEIGHT;
    bottom *= PIXEL_HEIGHT;
    corners[0].Set(left, top, 0.0f);
    corners[1].Set(right, top, 0.0f);
    corners[2].Set(right, bottom, 0.0f);
    corners[3].Set(left, bottom, 0.0f);
    uv[0].Set(0.0f, 0.0f);
    uv[1].Set(end, 0.0f);
    uv[2].Set(end, 1.0f);
    uv[3].Set(0.0f, 1.0f);
}

// The same for the frame.
void HudMeter__GetFrameQuad(HudMeter* self, HudMeterLayout* m, Vec3f* corners, Vec2f* uv) {
    float width = m->width;
    float left = m->x;
    float right = (m->flip ? -width : width) * m->scaleX + left;
    float top = m->y;
    float bottom = m->height * m->scaleY + top;
    left *= PIXEL_WIDTH;
    right *= PIXEL_WIDTH;
    top *= PIXEL_HEIGHT;
    bottom *= PIXEL_HEIGHT;
    corners[0].Set(left, top, 0.0f);
    corners[1].Set(right, top, 0.0f);
    corners[2].Set(right, bottom, 0.0f);
    corners[3].Set(left, bottom, 0.0f);
    uv[0].Set(0.0f, 0.0f);
    uv[1].Set(1.0f, 0.0f);
    uv[2].Set(1.0f, 1.0f);
    uv[3].Set(0.0f, 1.0f);
}

// The same for the marker, 32 pixels wide, at the start of the bar.
void HudMeter__GetMarkerQuad(HudMeter* self, HudMeterLayout* m, Vec3f* corners, Vec2f* uv) {
    float width = 32.0f;
    float left = m->x - 10.0f;
    float right;
    if (m->flip) right = left - width;
    else right = left + width;
    float top = m->y;
    float bottom = m->height * m->scaleY + top;
    left *= PIXEL_WIDTH;
    right *= PIXEL_WIDTH;
    top *= PIXEL_HEIGHT;
    bottom *= PIXEL_HEIGHT;
    corners[0].Set(left, top, 0.0f);
    corners[1].Set(right, top, 0.0f);
    corners[2].Set(right, bottom, 0.0f);
    corners[3].Set(left, bottom, 0.0f);
    uv[0].Set(0.0f, 0.0f);
    uv[1].Set(1.0f, 0.0f);
    uv[2].Set(1.0f, 1.0f);
    uv[3].Set(0.0f, 1.0f);
}
}

// Creates the quads. The bar starts empty, with a half transparent frame.
void HudMeter::Setup(int markerImage, float x, float y, float scaleX, float scaleY) {
    EffectHandle__SelectTextureSet((int)textures);
    Vec3f corners[4];
    Vec2f uv[4];
    layout.x = x;
    layout.y = y;
    layout.scaleX = scaleX;
    layout.scaleY = scaleY;
    HudMeter__GetFillQuad(this, &layout, corners, uv);
    fill = (EffectHandle*)EffectHandle__Create(kMeterFillImage, 0x8000, 0x2000, kMeterQuadFlags, corners, (Vec2f*)uv, 0, -1);
    HudMeter__GetFrameQuad(this, &layout, corners, uv);
    frame = (EffectHandle*)EffectHandle__Create(kMeterFrameImage, 0x8000, 0x2001, kMeterQuadFlags, corners, (Vec2f*)uv, 0, -1);
    HudMeter__GetMarkerQuad(this, &layout, corners, uv);
    marker = (EffectHandle*)EffectHandle__Create(markerImage, 0x8000, 0x2002, kMeterQuadFlags, corners, (Vec2f*)uv, 0, -1);
    EffectHandle__SetAlpha((int)fill, 0);
    EffectHandle__SetAlpha((int)frame, 0x7F);
    EffectHandle__SetAlpha((int)marker, 0x7F);
}

// Moves the fill towards the value, by at most 0.1 per call. The bar is opaque while the value is above 0.
void HudMeter::Update() {
    EffectHandle__SelectTextureSet((int)textures);
    float rest = value - layout.shown;
    float distance = __builtin_fabsf(rest);
    if (distance < 1e-07f) return;
    float limit = 0.1f;
    float step;
    if (limit < distance) step = limit;
    else step = distance;
    if (rest >= 0.0f) layout.shown += step;
    else layout.shown -= step;
    Vec3f corners[4];
    Vec2f uv[4];
    HudMeter__GetFillQuad(this, &layout, corners, uv);
    EffectHandle__Update((int)fill, 0x8000, 0x2000, kMeterQuadFlags, corners, (Vec2f*)uv, 0);
    if (value > 0.0f) {
        EffectHandle__SetAlpha((int)fill, 0xFF);
        EffectHandle__SetAlpha((int)frame, 0xFF);
        EffectHandle__SetAlpha((int)marker, 0xFF);
    } else {
        EffectHandle__SetAlpha((int)fill, 0);
        EffectHandle__SetAlpha((int)frame, 0x7F);
        EffectHandle__SetAlpha((int)marker, 0x7F);
    }
}

#undef PIXEL_WIDTH
#undef PIXEL_HEIGHT
