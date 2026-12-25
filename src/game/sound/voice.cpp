// Voice, one started sound of a player: constructor, destructor and the simple accessors.
#define OWNS_80267760
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"

extern "C" {
extern const char voiceVtable[] asm("_vt.5Voice");

int fn_8026849C(Voice* self);
}

extern "C" Voice* fn_80268384(Voice* self, SfxPlayer* player, SoundDef* def)
{
    self->state = kVoiceNew;
    self->channel = 0;
    self->paused = 0;
    self->player = player;
    self->def = def;
    OFF(const char*, self, 0x54) = voiceVtable;
    self->randomVolume = 1.0f;
    self->randomPitch = 0.0f;
    self->volume = 1.0f;
    self->reverb = 0.0f;
    self->dry = 1.0f;
    self->pitch = 0.0f;
    self->oneShot = fn_8026849C(self) ^ 1;
    self->looped = fn_8026849C(self);
    self->retryDelay = 1000;
    self->locked = 0;
    self->nextRetry = 0;
    self->handle = 0;
    self->nextUpdate = 0;
    self->next = 0;
    self->prev = 0;
    return self;
}

Voice::~Voice() { Voice__StopChannel(this); }

extern "C" SfxPlayer* fn_80268480(Voice* self) { return self->player; }

extern "C" SoundDef* fn_80268488(Voice* self) { return self->def; }

extern "C" char* fn_80268490(Voice* self) { return self->def->name; }

// Whether the sample is looped.
extern "C" int fn_8026849C(Voice* self) { return fn_8025E3D0((char*)(SoundDef*)self->def); }

extern "C" int fn_802684C0(Voice* self) { return self->channel != 0; }

extern "C" void fn_802684D8(Voice* self, SoundChannel* channel) { self->channel = channel; }
