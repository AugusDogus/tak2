// Speech of the avatar and of floaters: one line at a time, as a sound effect or as a stream of the dialog queue.
// AvatarVoice::volume is used as the reverb level of the lines, not as their volume.
#define OWNS_801C9E10
#include "game/functions.h"
#include "game/sound.h"
#include "game/offset.h"

extern "C" {
extern const char AvatarVoice__vtable[] asm("_vt.11AvatarVoice");
int PlaySound2D(const char* name, float volume, VoiceHandle** handle, float pitch) asm("Sfx__Play2D");
int PlaySound3D(const char* name, CActor* actor, float volume, float pitch, VoiceHandle** handle) asm("Sfx__Play3D");
int QueueStream(StreamQueue* queue, const char* name, StreamCallback onStart, StreamCallback onStop, void* user, int looped,
                float fadeIn, float reverb) asm("DialogStreamQueue__QueueWithCallbacks");
float AvatarVoice__ScaleVolume(float volume);
int AvatarVoice__PollSound(AvatarVoice* self);
int AvatarVoice__Stop(AvatarVoice* self);
void AvatarVoice__BeginStream(AvatarVoice* self);
void AvatarVoice__EndStream(AvatarVoice* self);

// Constructor. Without an actor the sounds are 2D.
AvatarVoice* AvatarVoice__Construct(AvatarVoice* self, CActor* actor) {
    self->sound = 0;
    OFF(const char*, self, 0x18) = AvatarVoice__vtable;
    self->actor = actor;
    self->volume = 1.0f;
    self->streaming = 0;
    return self;
}
}

AvatarVoice::~AvatarVoice() { AvatarVoice__Stop(this); }

extern "C" {
// Speaks a line as a sound effect; 0 if the voice is busy or the sound is missing.
int AvatarVoice__Say(AvatarVoice* self, const char* name, int priority, float volume) {
    if (self->IsBusy(priority, 0)) {
        CActor* actor = self->actor;
        void* sound = self->PlaySound(name, actor, AvatarVoice__ScaleVolume(volume), self->volume);
        if (sound) {
            self->Cancel(priority);
            self->sound = (int)sound;
            return 1;
        }
    }
    return 0;
}

// Speaks a line as a stream of the dialog queue; 0 if the voice is busy or the stream is missing.
int AvatarVoice__SayStream(AvatarVoice* self, const char* name, int priority, float volume) {
    if (!self->IsBusy(priority, 1)) return 0;
    if (!StreamQueue__StreamExists((char*)&gSound->dialog, (void*)name)) return 0;
    self->Cancel(priority);
    return self->PlayStream(name, AvatarVoice__ScaleVolume(volume), self->volume);
}

// Forgets a sound that has ended. Returns 1 while the voice speaks.
int AvatarVoice__PollSound(AvatarVoice* self) {
    if (self->sound) {
        if (!Sound__IsHandlePlaying(self->sound)) SfxLoop__Stop(&self->sound);
    }
    int speaking = 0;
    if (self->sound != 0 || self->streaming != 0) speaking = 1;
    return speaking;
}

// Returns 1 if the voice was speaking.
int AvatarVoice__Stop(AvatarVoice* self) {
    int speaking = AvatarVoice__PollSound(self);
    SfxLoop__Stop(&self->sound);
    if (self->streaming) StreamQueue__FadeOut(&gSound->dialog, 0.0f);    // fade out in no time
    return speaking;
}

// Scales a volume by the master volume of the sound effects.
float AvatarVoice__ScaleVolume(float volume) { return volume * Audio__GetMasterSfxVolume(gSound); }

// The dialog queue starts the stream of this voice.
void AvatarVoice__BeginStream(AvatarVoice* self) {
    if (self) {
        StreamQueue* dialog = &gSound->dialog;
        self->streaming = 1;
        self->savedVolume = dialog->volume;
        StreamQueue__SetVolume(dialog, AvatarVoice__ScaleVolume(self->streamVolume));
    }
}

// The dialog queue has stopped the stream of this voice.
void AvatarVoice__EndStream(AvatarVoice* self) {
    if (self) {
        float volume = self->savedVolume;
        self->streaming = 0;
        StreamQueue__SetVolume(&gSound->dialog, volume);
    }
}
}

// Returns 1 if a line of this priority may be spoken: 0 only in silence, 1 always, but a stream only if no other
// speaker has the dialog queue, 2 always.
int AvatarVoice::IsBusy(int priority, int stream) {
    if (priority == 0) return AvatarVoice__PollSound(this) ^ 1;
    if (priority == 1) {
        if (!stream) return 1;
        int allowed = 0;
        bool playing = gSound->dialog.stream != 0;
        if (!playing || streaming) allowed = 1;
        return allowed;
    }
    return priority == 2;
}

// Makes way for a new line; priority 2 also ends the stream of another speaker.
int AvatarVoice::Cancel(int priority) {
    if (priority == 2) {
        StreamQueue* dialog = &gSound->dialog;
        bool playing = dialog->stream != 0;
        if (playing) StreamQueue__Kill(dialog);
    }
    return AvatarVoice__Stop(this);
}

// Returns the handle of the sound, 0 on failure.
void* AvatarVoice::PlaySound(const char* name, CActor* actor, float volume, float reverb) {
    VoiceHandle* handle;
    int started;
    if (actor == 0) started = PlaySound2D(name, volume, &handle, 0.0f);
    else started = PlaySound3D(name, actor, volume, 0.0f, &handle);
    void* result;
    if (started) {
        Sound__SetHandleVolumeAndPitch(handle, reverb, 1.0f);   // despite its name it sets the reverb and dry levels
        result = handle;
    } else
        result = 0;
    return result;
}

int AvatarVoice::PlayStream(const char* name, float volume, float reverb) {
    StreamQueue* dialog = &gSound->dialog;
    streamVolume = volume;
    return QueueStream(dialog, name, (StreamCallback)AvatarVoice__BeginStream, (StreamCallback)AvatarVoice__EndStream, this, 0, 0.0f, reverb);
}
