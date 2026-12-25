// Voice, one started sound of a player: constructor, destructor and the simple accessors.
#include "game/functions.h"
#include "game/sound.h"

Voice::Voice(SfxPlayer* player, SoundDef* def)
{
    state = kVoiceNew;
    channel = 0;
    paused = 0;
    this->player = player;
    this->def = def;
    randomVolume = 1.0f;
    randomPitch = 0.0f;
    volume = 1.0f;
    reverb = 0.0f;
    dry = 1.0f;
    pitch = 0.0f;
    oneShot = Voice__IsSampleLooped(this) ^ 1;
    looped = Voice__IsSampleLooped(this);
    retryDelay = 1000;
    locked = 0;
    nextRetry = 0;
    handle = 0;
    nextUpdate = 0;
    next = 0;
    prev = 0;
}

Voice::~Voice() { Voice__StopChannel(this); }

extern "C" SfxPlayer* Voice__GetPlayer(Voice* self) { return self->player; }

extern "C" SoundDef* Voice__GetDef(Voice* self) { return self->def; }

extern "C" char* Voice__GetName(Voice* self) { return self->def->name; }

// Whether the sample is looped.
extern "C" int Voice__IsSampleLooped(Voice* self) { return SoundDef__IsLooped(self->def); }

extern "C" int Voice__HasChannel(Voice* self) { return self->channel != 0; }

extern "C" void Voice__SetChannel(Voice* self, SoundChannel* channel) { self->channel = channel; }
