// MusicStreamQueue, the queue of the music streams, and its table of the music tracks that the driver defines.
#define OWNS_8025DAE0
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"

inline void* operator new(unsigned, void* p) { return p; }

extern "C" {
extern void* lbl_80382210[];      // vtable of MusicStreamQueue

StreamQueue* fn_8025FF6C(StreamQueue* self);
void fn_8025DC50(MusicStreamQueue* self);
void fn_8025DEB8(MusicStreamQueue* self);
int StreamQueue_AddStream(StreamQueue* self, float fadeIn, const char* name, int looped, float reverb,
                          StreamCallback onStart, StreamCallback onStop, void* user, int kind) asm("fn_80260930");
}

// Constructor.
extern "C" MusicStreamQueue* MusicStreamQueue__Construct(MusicStreamQueue* self)
{
    fn_8025FF6C(self);
    OFF(void**, self, 0xB0) = lbl_80382210;
    Array<MusicTrack>* tracks = new (&self->tracks) Array<MusicTrack>(8, 4);
    tracks->f14 = 1;
    return self;
}

MusicStreamQueue::~MusicStreamQueue()
{
    MusicStreamQueue::Shutdown();
}

int MusicStreamQueue::Initialize(SoundDriver* d)
{
    if (!StreamQueue::Initialize(d)) return 0;
    fn_8025DC50(this);
    return 1;
}

void MusicStreamQueue::Shutdown()
{
    StreamQueue::Shutdown();
    fn_8025DEB8(this);
}

void MusicStreamQueue::Queue(const char* name, int looped, float fadeIn, float reverb)
{
    StreamQueue_AddStream(this, fadeIn, name, looped, reverb, 0, 0, 0, kStreamDvd);
}

// Copies the track definitions of the driver, those that have parts.
extern "C" void fn_8025DC50(MusicStreamQueue* self)
{
    for (int i = 0; i < self->driver->GetMusicTrackCount(); i++) {
        MusicTrackDef* def = self->driver->GetMusicTrackDef(i);
        if (!def) return;
        MusicTrack track;
        memset(&track, 0, sizeof(MusicTrack));
        strncpy(track.name, def->name, 0x3F);
        track.id = def->id;
        track.partCount = def->partCount;
        if (track.partCount > 0) {
            track.parts = PORT_NEW_ARR(MusicTrackPart, track.partCount);
            if (!track.parts) return;
            memset(track.parts, 0, track.partCount * sizeof(MusicTrackPart));
            Array<MusicTrack>* tracks = &self->tracks;
            for (int k = 0; k < track.partCount; k++) {
                MusicTrackPart* part = &track.parts[k];
                MusicTrackPartDef* partDef = &def->parts[k];
                part->kind = 2;
                strncpy(part->name, partDef->name, 0x3F);
                part->unk_88 = partDef->unk_44;
                part->unk_44 = partDef->unk_40;
            }
            tracks->Add(track);
        }
    }
}

// Frees the parts of all tracks and empties the table.
extern "C" void fn_8025DEB8(MusicStreamQueue* self)
{
    for (int i = 0; i < self->tracks.Count(); i++) {
        MusicTrackPart* parts = self->tracks.At(i).parts;
        if (parts) delete[] parts;
    }
    self->tracks.Clear();
}
