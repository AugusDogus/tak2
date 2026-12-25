// Voice2D: a voice with a fixed pan.
#include "game/functions.h"
#include "game/sound.h"

Voice2D::Voice2D(SfxPlayer* player, SoundDef* def) : Voice(player, def) { pan = 0.0f; }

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
