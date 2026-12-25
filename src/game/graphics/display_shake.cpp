// DisplayShake, the blur of the picture: the last frame is blended into the new one. Several effects can ask for it, the one
// with the smallest kind is shown.
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"

// How a kind of blur looks at full strength.
struct BlurLook {
    F32 alpha;                          // of the last frame
    F32 size;                           // eighths of a pixel
};

extern "C" {
extern const BlurLook kBlurLooks[3];     // for the kinds 0 to 2

// Constructor.
DisplayShake* MotionBlur__Construct(DisplayShake* self)
{
    MotionBlur__Reset(self);
    return self;
}

// Destructor.
void MotionBlur__Destroy(DisplayShake* self, int flags)
{
    MotionBlur__Reset(self);
    if (flags & 1) Heap_Delete(self);
}

// Adds a blur that stays for `hold` seconds and then fades out in `fade` seconds.
void MotionBlur__AddTimed(DisplayShake* self, int kind, float hold, float fade)
{
    if (self->count + 1 <= 3) {
        BlurEffect* effect = &self->effects[self->count];
        float now = gTime.time;
        if (effect->end < now) {
            float fadeStart = now + hold;
            float end = fadeStart + fade;
            effect->fadeStart = fadeStart;
            effect->end = end;
            effect->kind = kind;
            effect->source = 0;
        }
        self->count++;
        MotionBlur__Sort(self);
    }
}

// Adds a blur without an end that takes its strength (0 to 1) from *strength.
void MotionBlur__AddDriven(DisplayShake* self, int kind, const F32* strength)
{
    int n = self->count;
    if (n + 1 <= 3) {
        BlurEffect* effect = &self->effects[n];
        effect->kind = kind;
        effect->source = strength;
        effect->end = 3.39e38f;
        self->count++;
        MotionBlur__Sort(self);
    }
}

// Every frame: removes the effects that have ended and sets the blur of the first one.
void MotionBlur__Update(DisplayShake* self)
{
    float now = gTime.time;
    int i;
    for (i = 0; i < self->count; i++) {
        if (self->effects[i].end <= now) {
            self->effects[i].kind = kBlur_None;
            MotionBlur__Sort(self);
            self->count--;
        }
    }
    for (i = 0; i < self->count; i++) {
        BlurEffect* effect = &self->effects[i];
        if (effect->source) {
            effect->strength = *effect->source;
        } else {
            float faded;
            if (effect->fadeStart < now) faded = (now - effect->fadeStart) / (effect->end - effect->fadeStart);
            else faded = 0.0f;
            effect->strength = 1.0f - faded;
        }
    }
    if (self->count > 0)
        Gfx__SetBlur((int)(kBlurLooks[self->effects[0].kind].alpha * self->effects[0].strength),
                    (int)(kBlurLooks[self->effects[0].kind].size * self->effects[0].strength));
    else
        Gfx__SetBlur(0, 0);
}

// Removes all effects and switches the blur off.
void MotionBlur__Reset(DisplayShake* self)
{
    for (int i = 0; i < 4; i++) {
        self->effects[i].end = 0.0f;
        self->effects[i].fadeStart = 0.0f;
        self->effects[i].strength = 0.0f;
        self->effects[i].source = 0;
        self->effects[i].kind = kBlur_None;
    }
    self->count = 0;
    Gfx__SetBlur(0, 0);
}

// Sorts the effects by kind.
void MotionBlur__Sort(DisplayShake* self)
{
    for (int i = 0; i < self->count; i++) {
        BlurEffect* a = &self->effects[i];
        for (int j = i; j < self->count; j++) {
            BlurEffect* b = &self->effects[j];
            if (b->kind < a->kind) {
                BlurEffect t = *a;
                *a = *b;
                *b = t;
            }
        }
    }
}

}
