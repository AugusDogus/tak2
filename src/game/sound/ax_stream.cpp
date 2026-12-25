// Streams that a hardware voice decodes from ARAM (.dsp files).
#define OWNS_8026184C
#include "game/functions.h"
#include "game/sound.h"

enum { kVoiceStateStop = 0, kVoiceStateRun = 1 };           // of AXSetVoiceState

extern "C" {
int DVDCancel(void* file);
int DVDClose(void* file);
}

inline Stream::~Stream() {}

AxStream::~AxStream()
{
    driver->axStream = 0;
    for (int i = 0; i < 2; i++) {
        if (buffers[i].reading) DVDCancel(&buffers[i]);
        if (buffers[i].open) DVDClose(&buffers[i]);
        while (buffers[i].uploading) {}
        if (buffers[i].data) MemFree(buffers[i].data);
    }
    if (voice) AXFreeVoice(voice);
}

// Starts at once if both buffers are filled, otherwise as soon as they are.
int AxStream::Play()
{
    if (voice) {
        int wait;
        if (ready) {
            playing = 1;
            AXSetVoiceState(voice, kVoiceStateRun);
            wait = 0;
        } else {
            wait = 1;
        }
        playWhenReady = wait;
    }
    return 1;
}

int AxStream::GetPosition() { return position; }
