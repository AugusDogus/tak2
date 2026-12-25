// Voice2D: a voice with a fixed pan.
#define OWNS_802665F8
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"

extern "C" {
extern char kVoice2DVtable[] asm("_vt.7Voice2D");
void Voice2D__ApplyPan(Voice2D* self);
}

// Constructor.
extern "C" Voice2D* Voice2D__Construct(Voice2D* self, SfxPlayer* player, SoundDef* def)
{
    Voice__Construct(self, (int)player, (int)def);
    OFF(char*, self, 0x54) = kVoice2DVtable;
    self->pan = 0.0f;
    return self;
}

Voice2D::~Voice2D() {}

int Voice2D::GetKind() { return kSound2D; }

// -1 is left, 1 is right.
extern "C" void Voice2D__SetPan(Voice2D* self, float pan)
{
    self->pan = Clamp(pan, -1.0f, 1.0f);
    Voice2D__ApplyPan(self);
}

// Hands the pan to the channel, if the voice has one.
extern "C" void Voice2D__ApplyPan(Voice2D* self)
{
    if (self->channel) SoundChannel__SetPan(self->channel, self->pan);
}

void Voice2D::ApplyAll()
{
    Voice::ApplyAll();
    Voice2D__ApplyPan(this);
}
