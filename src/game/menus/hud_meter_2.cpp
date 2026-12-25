// The health bar of an enemy: the corners of its three quads, their creation and the bar that follows the value.
#define OWNS_80064218
#include "game/functions.h"
#include "game/effect.h"
#include "game/menu.h"

// The part of a HudMeter that places its quads, from HudMeter::x to HudMeter::shown.
struct MeterLayout {
    F32 x, y;
    F32 width, height;
    F32 u0, u1;
    F32 scaleX, scaleY;
    S32 flip;
    F32 shown;
};

struct MeterUv {
    F32 u, v;
    MeterUv() {}
    void Set(float a, float b) { u = a; v = b; }
};

// Images in meters.dbl.
enum { kMeterFrameImage = 0x1A, kMeterFillImage = 0x1B };

enum { kMeterQuadFlags = kQuadWhite | kQuadTintAlpha };

// The layout uses pixels of a 512 x 448 screen, the quads parts of the screen.
#define PIXEL_WIDTH (1.0f / 512.0f)
#define PIXEL_HEIGHT (1.0f / 448.0f)

static inline MeterLayout* Layout(HudMeter* m) { return (MeterLayout*)&m->x; }

extern "C" {
// Corners of the fill. It ends at the texture coordinate that belongs to the shown value.
void HudMeter__GetFillQuad(void* self, void* meterLayout, Vec3f* corners, void* texCoords) {
    MeterLayout* m = (MeterLayout*)meterLayout;
    MeterUv* uv = (MeterUv*)texCoords;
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

// Corners of the frame.
void HudMeter__GetFrameQuad(void* self, void* meterLayout, Vec3f* corners, void* texCoords) {
    MeterLayout* m = (MeterLayout*)meterLayout;
    MeterUv* uv = (MeterUv*)texCoords;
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

// Corners of the marker, 32 pixels wide, at the start of the bar.
void HudMeter__GetMarkerQuad(void* self, void* meterLayout, Vec3f* corners, void* texCoords) {
    MeterLayout* m = (MeterLayout*)meterLayout;
    MeterUv* uv = (MeterUv*)texCoords;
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
    MeterUv uv[4];
    this->x = x;
    this->y = y;
    this->scaleX = scaleX;
    this->scaleY = scaleY;
    HudMeter__GetFillQuad(this, Layout(this), corners, uv);
    fill = (EffectHandle*)EffectHandle__Create(kMeterFillImage, 0x8000, 0x2000, kMeterQuadFlags, corners, uv, 0, -1);
    HudMeter__GetFrameQuad(this, Layout(this), corners, uv);
    frame = (EffectHandle*)EffectHandle__Create(kMeterFrameImage, 0x8000, 0x2001, kMeterQuadFlags, corners, uv, 0, -1);
    HudMeter__GetMarkerQuad(this, Layout(this), corners, uv);
    marker = (EffectHandle*)EffectHandle__Create(markerImage, 0x8000, 0x2002, kMeterQuadFlags, corners, uv, 0, -1);
    EffectHandle__SetAlpha(fill, 0);
    EffectHandle__SetAlpha(frame, 0x7F);
    EffectHandle__SetAlpha(marker, 0x7F);
}

// Moves the fill towards the value, by at most 0.1 per call. The bar is opaque while the value is above 0.
void HudMeter::Update() {
    EffectHandle__SelectTextureSet((int)textures);
    float rest = value - shown;
    float distance = __builtin_fabsf(rest);
    if (distance < 1e-07f) return;
    float limit = 0.1f;
    float step;
    if (limit < distance) step = limit;
    else step = distance;
    if (rest >= 0.0f) shown += step;
    else shown -= step;
    Vec3f corners[4];
    MeterUv uv[4];
    HudMeter__GetFillQuad(this, Layout(this), corners, uv);
    EffectHandle__Update((int)fill, 0x8000, 0x2000, kMeterQuadFlags, corners, uv, 0);
    if (value > 0.0f) {
        EffectHandle__SetAlpha(fill, 0xFF);
        EffectHandle__SetAlpha(frame, 0xFF);
        EffectHandle__SetAlpha(marker, 0xFF);
    } else {
        EffectHandle__SetAlpha(fill, 0);
        EffectHandle__SetAlpha(frame, 0x7F);
        EffectHandle__SetAlpha(marker, 0x7F);
    }
}
