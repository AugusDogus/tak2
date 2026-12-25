// Shape of the rope of a zip line in the current frame, and the type name of CZipline.
#define OWNS_800B0C60
#include "game/functions.h"
#include "game/chain.h"
#include "game/devices.h"

static inline float X(const Vec2f& v) { return v.x; }
static inline float Y(const Vec2f& v) { return v.y; }
static inline Vec3f& LinkPos(ZiplineChain* self, int i) { return self->links[i].pos; }
static inline Vec3f Lerp(const Vec3f& a, const Vec3f& b, float t) { return a + (b - a) * t; }

// Places the links: the rest shape moved by the swing, which is given across the rope and up. An empty rope swings as a
// parabola. With a load the links within one link length of it move fully, those up to two lengths away change over to the
// straight line from the load to the end of the rope, and the others are on that line.
extern "C" void ZiplineChain__UpdateLinks(ZiplineChain* self)
{
    Vec3f offset(X(self->swing.pos) * cosf(self->yaw), Y(self->swing.pos), X(self->swing.pos) * -sinf(self->yaw));
    if (self->loadMass == 0.0f) {
        // The last swing has died down: back to the rest shape.
        if (self->loadMass == 0.0f && Abs(self->swing.pos.LenSq()) < 0.05f * 0.05f && Abs(self->swing.vel.LenSq()) < 0.01f * 0.01f) {
            for (int i = 0; i < self->count; i++) LinkPos(self, i) = self->rest[i];
            self->swing.pos.Zero();
            self->swing.vel.Zero();
            self->sag = 0.0f;
            self->swingAngle = 0.0f;
            self->loaded = 0;
            self->sagLimit = 0.0f;
        } else {
            float step = 1.0f / (float)self->count;
            float u = step + -0.5f;
            for (int i = 1; i < self->count; i++) {
                float weight = 1.0f + u * -4.0f * u;
                LinkPos(self, i) = self->rest[i] + offset * weight;
                u += step;
            }
        }
    } else {
        int loadLink = (int)((float)self->count * self->loadPos);
        if (loadLink > self->count - 1) loadLink = self->count - 1;
        float step = 1.0f / (float)self->count;
        float twoSteps = 2.0f * step;
        Vec3f nearest;          // position of the last link near the load
        int i, nearestLink;
        for (i = loadLink; i > 0; i--) {
            float t = self->loadPos - (float)i * step;
            if (t <= step || i == loadLink) {
                nearestLink = i;
                nearest = self->rest[i] + offset;
                LinkPos(self, i) = nearest;
            } else if (t <= twoSteps) {
                t = t / step - 1.0f;
                nearestLink = i;
                Vec3f moved = self->rest[i] + offset;
                Vec3f straight = self->rest[0] + (self->rest[i + 1] + offset - self->rest[0]) * ((float)i / (float)(i + 1));
                nearest = moved + (straight - moved) * t;
                LinkPos(self, i) = nearest;
            } else {
                LinkPos(self, i) = Lerp(self->rest[0], nearest, (float)i / (float)nearestLink);
            }
        }
        int last = self->count - 1;
        for (i = loadLink + 1; i < last; i++) {
            float t = (float)i * step - self->loadPos;
            if (t < step) {
                nearestLink = i;
                nearest = self->rest[i] + offset;
                LinkPos(self, i) = nearest;
            } else if (t < twoSteps) {
                t = t / step - 1.0f;
                nearestLink = i;
                Vec3f moved = self->rest[i] + offset;
                Vec3f straight = self->rest[last] +
                                 (self->rest[i - 1] + offset - self->rest[last]) * ((float)(last - i) / (float)(last - (i - 1)));
                nearest = moved + (straight - moved) * t;
                LinkPos(self, i) = nearest;
            } else {
                float k = (float)(last - i) / (float)(last - nearestLink);
                LinkPos(self, i) = Lerp(self->rest[last], nearest, k);
            }
        }
    }
    if (self->indicator) self->transferPos = *ZiplineChain__GetPoint(self, self->transferPoint);
    BoneChain__PoseBones(self);
}

// CZipline::GetTypeName
extern "C" const char* CZipline__GetTypeName(CZipline* self) { return "Zipline"; }
