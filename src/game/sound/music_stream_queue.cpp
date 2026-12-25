// MusicStreamQueue, the queue of the music streams, and its table of the music tracks that the driver defines.
#include "game/functions.h"
#include "game/sound.h"

// The word has no known meaning.
static inline void SetArrayWord(Array<MusicTrack>& tracks, int value) { tracks.f14 = value; }

MusicStreamQueue::MusicStreamQueue() : tracks(8, 4) { SetArrayWord(tracks, 1); }

MusicStreamQueue::~MusicStreamQueue()
{
    MusicStreamQueue::Shutdown();
}

int MusicStreamQueue::Initialize(SoundDriver* d)
{
    if (!StreamQueue::Initialize(d)) return 0;
    MusicStreamQueue__CopyTracks(this);
    return 1;
}

void MusicStreamQueue::Shutdown()
{
    StreamQueue::Shutdown();
    MusicStreamQueue__ClearTracks(this);
}

void MusicStreamQueue::Queue(const char* name, int looped, float fadeIn, float reverb)
{
    StreamQueue__AddRequest(this, fadeIn, name, looped, reverb, 0, 0, 0, kStreamDvd);
}

// Functions named Dropped, here and in the other files of this unit, stand for functions that retail does not have: its linker dropped
// what nothing calls, but kept the constants. Their code is a guess that fits the constants.
void MusicStreamQueue__Dropped(MusicStreamQueue* self, const char* name) { self->Queue(name, 0, 0.0f, 0.0f); }

// Copies the track definitions of the driver, those that have parts.
extern "C" void MusicStreamQueue__CopyTracks(MusicStreamQueue* self)
{
    for (int i = 0; i < self->driver->GetMusicTrackCount(); i++) {
        MusicTrackDef* def = self->driver->GetMusicTrackDef(i);
        if (!def) return;
        MusicTrack track;
        memset(&track, 0, sizeof(MusicTrack));
        strncpy(track.name, def->name, sizeof(track.name) - 1);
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
                part->kind = kStreamDelay;
                strncpy(part->name, partDef->name, sizeof(part->name) - 1);
                part->unk_88 = partDef->unk_44;
                part->unk_44 = partDef->unk_40;
            }
            tracks->Add(track);
        }
    }
}

// Frees the parts of all tracks and empties the table.
extern "C" void MusicStreamQueue__ClearTracks(MusicStreamQueue* self)
{
    for (int i = 0; i < self->tracks.Count(); i++) {
        MusicTrackPart* parts = self->tracks.At(i).parts;
        if (parts) delete[] parts;
    }
    self->tracks.Clear();
}
