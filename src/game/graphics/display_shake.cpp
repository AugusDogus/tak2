// DisplayShake, the blur of the picture: the last frame is blended into the new one. Several effects can ask for it, the one
// with the smallest kind is shown.
#define OWNS_802F1B10
#include "game/functions.h"
#include "game/engine.h"

// Kinds 0 to 2 are the rows of lbl_803A9820.
enum BlurKind {
    kBlur_Cutscene = 1,
    kBlur_Turbo = 2,                    // of the board, and of the flea in flight
    kBlur_None = 3
};

struct BlurEffect {
    S32 kind;                           // BlurKind
    F32 end;                            // game time
    F32 fadeStart;                      // 0x08, full strength until then, 0 at the end
    F32 strength;                       // 0x0C
    const F32* source;                  // 0x10, gives the strength if it is not 0
};
SIZE_CHECK(BlurEffect, 0x14);

struct DisplayShake {
    BlurEffect effects[4];              // in ascending order of kind; the last is never used
    S32 count;
};
SIZE_CHECK(DisplayShake, 0x54);

struct BlurLook {
    F32 alpha;                          // of the last frame
    F32 size;                           // eighths of a pixel
};

extern "C" {
extern const BlurLook lbl_803A9820[3];

void DisplayShake__Reset(DisplayShake* self);
void DisplayShake__Sort(DisplayShake* self);

// Constructor.
DisplayShake* DisplayShake__Construct(DisplayShake* self)
{
    DisplayShake__Reset(self);
    return self;
}

// Destructor.
void DisplayShake__Destroy(DisplayShake* self, int flags)
{
    DisplayShake__Reset(self);
    if (flags & 1) Heap_Delete(self);
}

// Adds a blur that stays for `hold` seconds and then fades out in `fade` seconds.
void DisplayShake__AddTimed(DisplayShake* self, int kind, float hold, float fade)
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
        DisplayShake__Sort(self);
    }
}

// Adds a blur without an end that takes its strength (0 to 1) from *strength.
void DisplayShake__AddDriven(DisplayShake* self, int kind, const F32* strength)
{
    int n = self->count;
    if (n + 1 <= 3) {
        BlurEffect* effect = &self->effects[n];
        effect->kind = kind;
        effect->source = strength;
        effect->end = 3.39e38f;
        self->count++;
        DisplayShake__Sort(self);
    }
}

// Every frame: removes the effects that have ended and sets the blur of the first one.
void DisplayShake__Update(DisplayShake* self)
{
    float now = gTime.time;
    int i;
    for (i = 0; i < self->count; i++) {
        if (self->effects[i].end <= now) {
            self->effects[i].kind = kBlur_None;
            DisplayShake__Sort(self);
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
        Gfx__SetBlur((int)(lbl_803A9820[self->effects[0].kind].alpha * self->effects[0].strength),
                    (int)(lbl_803A9820[self->effects[0].kind].size * self->effects[0].strength));
    else
        Gfx__SetBlur(0, 0);
}

// Removes all effects and switches the blur off.
void DisplayShake__Reset(DisplayShake* self)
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
void DisplayShake__Sort(DisplayShake* self)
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
