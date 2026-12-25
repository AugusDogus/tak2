// AxStream, a .dsp file that a hardware voice decodes from ARAM: its destructor, start and position. ax_stream_2.cpp has the rest.
#include "game/functions.h"
#include "game/sound.h"

extern "C" {
int DVDCancel(DvdCommandBlock* block);
int DVDClose(DvdFileInfo* file);
}

inline Stream::~Stream() {}

AxStream::~AxStream()
{
    driver->axStream = 0;
    for (int i = 0; i < 2; i++) {
        if (buffers[i].reading) DVDCancel(&buffers[i].file.block);
        if (buffers[i].open) DVDClose(&buffers[i].file);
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
            AXSetVoiceState(voice, kAxVoiceRun);
            wait = 0;
        } else {
            wait = 1;
        }
        playWhenReady = wait;
    }
    return 1;
}

int AxStream::GetPosition() { return position; }
