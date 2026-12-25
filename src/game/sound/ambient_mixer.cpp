// AmbientMixer, which fades between the background sounds of the zones, and AmbientTrack, one such sound.
#define OWNS_80264854
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"

extern "C" {
extern char lbl_80382318[];             // vtables of FadeCurve, FadeInCurve and FadeOutCurve
extern char lbl_803822C8[];
extern char lbl_803822F0[];

int SetVoicePan(float pan, SfxPlayer* player, VoiceHandle* voice) asm("fn_80263FDC");

int fn_802648D4(SfxPlayer* player, VoiceHandle* voice, float volume);
int SfxPlayer__StartVoice(SfxPlayer* player, VoiceHandle* voice);
int SfxPlayer__StopVoice(SfxPlayer* player, GP(VoiceHandle)* voice);

void AmbientMixer__StopVoices(AmbientMixer* self);
void AmbientMixer__StartTrack(AmbientMixer* self, float volume);
void AmbientMixer__BeginFadeIn(AmbientMixer* self, unsigned now, float volume);
void AmbientMixer__BeginFadeOut(AmbientMixer* self, unsigned now);
void AmbientMixer__SwitchToPendingTrack(AmbientMixer* self, unsigned now);
unsigned AmbientMixer__ComputeNextTriggerTime(AmbientMixer* self, unsigned now);

int AmbientTrack__Reset(AmbientTrack* self);
int fn_8026556C(AmbientTrack* self);
int AmbientTrack__Differs(AmbientTrack* a, AmbientTrack* b);
AmbientTrack* AmbientTrack__Copy(AmbientTrack* self, const AmbientTrack* other);
int AmbientTrack__HasRepeatDelay(AmbientTrack* self);
char* fn_8026568C(AmbientTrack* self);
int fn_80265690(AmbientTrack* self);
float fn_80265698(AmbientTrack* self);
int fn_802656A0(AmbientTrack* self);
int fn_802656A8(AmbientTrack* self);
float fn_802656B0(AmbientTrack* self);
float fn_802656B8(AmbientTrack* self);
}

static inline float Seconds(unsigned ms) { return (float)ms * 0.001f; }
static inline int HasSound(AmbientTrack* track) { return fn_8026556C(track) == 0; }

// Constructor of a FadeInCurve or FadeOutCurve; the base class sets its own vtable and the scale.
template <class Curve> static inline void InitCurve(Curve* curve, void* vtable)
{
    OFF(void*, curve, 8) = lbl_80382318;
    curve->scale = 1.0f;
    curve->start = 0.0f;
    curve->length = 1.0f;
    OFF(void*, curve, 8) = vtable;
}

extern "C" {

// Constructor.
AmbientMixer* fn_80264CB8(AmbientMixer* self)
{
    InitCurve(&self->fadeIn, lbl_803822C8);
    InitCurve(&self->fadeOut, lbl_803822F0);
    self->player = 0;
    self->right = 0;
    self->left = 0;
    AmbientTrack__Reset(&self->current);
    AmbientTrack__Reset(&self->pending);
    self->nextTrigger = 0;
    self->state = kAmbientIdle;
    return self;
}

// Destructor.
void fn_80264D64(AmbientMixer* self, int flags)
{
    AmbientMixer__StopVoices(self);
    OFF(void*, &self->fadeOut, 8) = lbl_80382318;
    OFF(void*, &self->fadeIn, 8) = lbl_80382318;
    if (flags & 1) delete (char*)self;
}

void fn_80264DB4(AmbientMixer* self, SfxPlayer* player) { self->player = player; }

// Stops the sound at once and forgets the next one.
void fn_80264DBC(AmbientMixer* self)
{
    AmbientMixer__StopVoices(self);
    AmbientTrack__Reset(&self->pending);
}

// Asks for another background sound; fn_80264E3C fades over to it.
void AmbientMixer__QueueTrack(AmbientMixer* self, AmbientTrack* track)
{
    if (AmbientTrack__Differs(track, &self->current)) AmbientTrack__Copy(&self->pending, track);
}

// Update, now in ms.
void fn_80264E3C(AmbientMixer* self, unsigned now)
{
    int state = self->state;
    if (state == kAmbientIdle) {
        if (fn_8026556C(&self->pending) != 1) AmbientMixer__SwitchToPendingTrack(self, now);
    } else if (state == kAmbientFadeIn) {
        FadeInCurve* curve = &self->fadeIn;
        float time = Seconds(now);
        float volume = curve->Get(time);
        if (self->player) {
            fn_802648D4(self->player, self->left, volume);
            fn_802648D4(self->player, self->right, volume);
        }
        if (time - curve->start - curve->length > 0.0f) self->state = kAmbientPlaying;
    } else if (state == kAmbientFadeOut) {
        FadeOutCurve* curve = &self->fadeOut;
        float time = Seconds(now);
        float volume = curve->Get(time);
        if (self->player) {
            fn_802648D4(self->player, self->left, volume);
            fn_802648D4(self->player, self->right, volume);
        }
        if (time - curve->start - curve->length > 0.0f) AmbientMixer__StopVoices(self);
    } else if (state == kAmbientPlaying) {
        unsigned trigger = self->nextTrigger;
        if (trigger && now > trigger) {
            AmbientMixer__StartTrack(self, 1.0f);
            self->nextTrigger = AmbientMixer__ComputeNextTriggerTime(self, now);
        }
        if (fn_8026556C(&self->pending) != 1) {
            if (AmbientTrack__HasRepeatDelay(&self->current)) AmbientMixer__StopVoices(self);
            else AmbientMixer__BeginFadeOut(self, now);
        }
    }
}

void AmbientMixer__StopVoices(AmbientMixer* self)
{
    if (self->player) {
        SfxPlayer__StopVoice(self->player, &self->left);
        SfxPlayer__StopVoice(self->player, &self->right);
    }
    AmbientTrack__Reset(&self->current);
    self->state = kAmbientIdle;
}

// Plays the current track; volume scales the volume of the track. A stereo track is two sounds, NAME + "L" on the left
// and NAME + "R" on the right.
void AmbientMixer__StartTrack(AmbientMixer* self, float volume)
{
    if (!self->player) return;
    AmbientTrack* track = &self->current;
    if (!HasSound(track)) return;
    SfxPlayer__StopVoice(self->player, &self->left);
    SfxPlayer__StopVoice(self->player, &self->right);
    if (!fn_80265690(track)) {
        self->left = self->player->CreateVoiceForSound(fn_8026568C(track));
        fn_802648D4(self->player, self->left, fn_80265698(track) * volume);
        SfxPlayer__StartVoice(self->player, self->left);
        return;
    }
    char leftName[40];
    char rightName[40];
    strcpy(leftName, fn_8026568C(track));
    strcat(leftName, "L");
    strcpy(rightName, fn_8026568C(track));
    strcat(rightName, "R");
    self->left = self->player->CreateVoiceForSound(leftName);
    fn_802648D4(self->player, self->left, fn_80265698(track) * volume);
    SetVoicePan(-1.0f, self->player, self->right);      // a slip of the original: the left voice is meant
    SfxPlayer__StartVoice(self->player, self->left);
    self->right = self->player->CreateVoiceForSound(rightName);
    fn_802648D4(self->player, self->right, fn_80265698(track) * volume);
    SetVoicePan(1.0f, self->player, self->right);
    SfxPlayer__StartVoice(self->player, self->right);
}

void AmbientMixer__BeginFadeIn(AmbientMixer* self, unsigned now, float volume)
{
    FadeInCurve* curve = &self->fadeIn;
    curve->Go(Seconds(now));
    curve->scale = volume;
    curve->length = fn_802656B0(&self->current);
    self->state = kAmbientFadeIn;
}

// A slip of the original: the fade time of the track is stored in fadeIn, so every fade out takes the 1 second that the
// constructor sets.
void AmbientMixer__BeginFadeOut(AmbientMixer* self, unsigned now)
{
    FadeOutCurve* curve = &self->fadeOut;
    curve->Go(Seconds(now));
    self->fadeIn.length = fn_802656B8(&self->current);
    self->state = kAmbientFadeOut;
}

// Makes the pending track the current one. A repeated track starts after its delay, a looped one fades in now.
void AmbientMixer__SwitchToPendingTrack(AmbientMixer* self, unsigned now)
{
    AmbientTrack* pending = &self->pending;
    AmbientTrack* current = &self->current;
    AmbientTrack__Copy(current, pending);
    AmbientTrack__Reset(pending);
    int repeats = AmbientTrack__HasRepeatDelay(current);
    if (repeats) {
        self->nextTrigger = AmbientMixer__ComputeNextTriggerTime(self, now);
        self->state = kAmbientPlaying;
    } else {
        AmbientMixer__StartTrack(self, 0.0f);
        AmbientMixer__BeginFadeIn(self, now, fn_80265698(current));
        self->nextTrigger = repeats;
    }
}

// Time of the next play of a repeated track, in ms.
unsigned AmbientMixer__ComputeNextTriggerTime(AmbientMixer* self, unsigned now)
{
    AmbientTrack* track = &self->current;
    int minDelay = fn_802656A0(track);
    int maxDelay = fn_802656A8(track);
    return now + fn_8020CB54(minDelay, maxDelay);
}

// Constructor from a record of the zone table.
AmbientTrack* AmbientTrack__InitFromDef(AmbientTrack* self, const EnvZoneDef* def)
{
    strcpy(self->name, def->ambientName);
    self->stereo = def->flags & 1;
    self->volume = def->ambientVolume;
    self->minDelay = def->minDelay;
    self->maxDelay = def->maxDelay;
    self->fadeIn = def->fadeIn;
    self->fadeOut = def->fadeOut;
    return self;
}

// Returns nothing.
int AmbientTrack__Reset(AmbientTrack* self)
{
    self->name[0] = 0;
    self->stereo = 0;
    self->volume = 1.0f;
    self->maxDelay = 0;
    self->fadeOut = 1.0f;
    self->minDelay = 0;
    self->fadeIn = 1.0f;
}

// Whether there is no sound.
int fn_8026556C(AmbientTrack* self) { return self->name[0] == 0; }

// Ignores the fade times.
int AmbientTrack__Differs(AmbientTrack* a, AmbientTrack* b)
{
    return strcmp(a->name, b->name) != 0 || a->stereo != b->stereo || a->volume != b->volume || a->minDelay != b->minDelay
        || a->maxDelay != b->maxDelay;
}

AmbientTrack* AmbientTrack__Copy(AmbientTrack* self, const AmbientTrack* other)
{
    strcpy(self->name, other->name);
    self->stereo = other->stereo;
    self->volume = other->volume;
    self->minDelay = other->minDelay;
    self->maxDelay = other->maxDelay;
    self->fadeIn = other->fadeIn;
    self->fadeOut = other->fadeOut;
    return self;
}

int AmbientTrack__HasRepeatDelay(AmbientTrack* self) { return self->minDelay || self->maxDelay; }

char* fn_8026568C(AmbientTrack* self) { return self->name; }

int fn_80265690(AmbientTrack* self) { return self->stereo; }

float fn_80265698(AmbientTrack* self) { return self->volume; }

int fn_802656A0(AmbientTrack* self) { return self->minDelay; }

int fn_802656A8(AmbientTrack* self) { return self->maxDelay; }

float fn_802656B0(AmbientTrack* self) { return self->fadeIn; }

float fn_802656B8(AmbientTrack* self) { return self->fadeOut; }

}
