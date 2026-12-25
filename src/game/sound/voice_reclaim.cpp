// The policies by which a sound group without a free channel chooses the voice that loses its own.
#define OWNS_802665F8
#include "game/functions.h"
#include "game/sound.h"

extern "C" {
Voice* SoundGroup__NextReclaimCandidate(VoiceReclaim* self, Voice* voice);
Voice* SoundGroup__NextReclaimCandidateAfter(VoiceReclaim* self, Voice* voice);
int VoiceReclaim__IsQuieter(VoiceReclaim* self, Voice* a, Voice* b);
int VoiceReclaim__IsFarther(VoiceReclaim* self, Voice* a, float distSqA, Voice* b, float distSqB);
}

// The object of a policy (VoiceReclaimPolicy).
extern "C" VoiceReclaim* VoiceReclaim__Get(int policy) { return lbl_803A8BE4[policy]; }

// The first voice from this one on that has a channel and is not locked.
extern "C" Voice* SoundGroup__NextReclaimCandidate(VoiceReclaim* self, Voice* voice)
{
    for (; voice; voice = voice->next)
        if (Voice__HasChannel(voice) && !Voice__IsLocked(voice)) break;
    return voice;
}

// The next candidate after this voice.
extern "C" Voice* SoundGroup__NextReclaimCandidateAfter(VoiceReclaim* self, Voice* voice)
{
    Voice* next;
    if (voice) next = SoundGroup__NextReclaimCandidate(self, voice->next);
    else next = 0;
    return next;
}

extern "C" Voice3D* SoundGroup__CastToVoice3D(VoiceReclaim* self, Voice* voice)
{
    return voice ? (voice->GetKind() == kSound3D ? (Voice3D*)voice : 0) : 0;
}

extern "C" int SoundGroup__CountReclaimCandidates(VoiceReclaim* self, Voice* first)
{
    int count = 0;
    for (Voice* voice = SoundGroup__NextReclaimCandidate(self, first); voice; voice = SoundGroup__NextReclaimCandidateAfter(self, voice)) count++;
    return count;
}

// VoiceReclaimNone::Pick
extern "C" Voice* VoiceReclaim__PickNone(VoiceReclaimNone* self, SoundDriver* driver, Voice* first, Voice* candidate) { return 0; }

// The first voice that can lose its channel, unless the candidate comes before it.
extern "C" Voice* VoiceReclaim__PickFirst(VoiceReclaimFirst* self, SoundDriver* driver, Voice* first, Voice* candidate)
{
    Voice* found = SoundGroup__NextReclaimCandidate(self, first);
    for (Voice* voice = first; voice; voice = voice->next) {
        if (voice == candidate) return 0;
        if (voice == found) return voice;
    }
    return 0;
}

extern "C" Voice* VoiceReclaim__PickRandom(VoiceReclaimRandom* self, SoundDriver* driver, Voice* first, Voice* candidate)
{
    int count = SoundGroup__CountReclaimCandidates(self, first);
    if (count != 0) {
        int n = rand() % count;
        for (Voice* voice = SoundGroup__NextReclaimCandidate(self, first); voice; voice = SoundGroup__NextReclaimCandidateAfter(self, voice))
            if (n-- == 0) return voice;
    }
    return 0;
}

// The quietest voice, if it is quieter than the candidate.
extern "C" Voice* VoiceReclaim__PickQuietest(VoiceReclaimQuietest* self, SoundDriver* driver, Voice* first, Voice* candidate)
{
    Voice* best = SoundGroup__NextReclaimCandidate(self, first);
    for (Voice* voice = SoundGroup__NextReclaimCandidateAfter(self, best); voice; voice = SoundGroup__NextReclaimCandidateAfter(self, voice))
        if (VoiceReclaim__IsQuieter(self, voice, best)) best = voice;
    if (!candidate || VoiceReclaim__IsQuieter(self, best, candidate)) return best;
    return 0;
}

// Of two voices with the same volume, the one that started first counts as quieter.
extern "C" int VoiceReclaim__IsQuieter(VoiceReclaim* self, Voice* a, Voice* b)
{
    float volumeA = Voice__GetVolume(a);
    float volumeB = Voice__GetVolume(b);
    if (__builtin_fabsf(volumeA - volumeB) < 0.0000001f) {
        unsigned startA = Voice__GetStartTime(a);
        unsigned startB = Voice__GetStartTime(b);
        return startA < startB;
    }
    return volumeA < volumeB;
}

// VoiceReclaimFarthest::Pick: the 3D voice farthest from its nearest listener, if it is farther away than the candidate.
extern "C" Voice* VoiceReclaim__PickFarthest(VoiceReclaimFarthest* self, SoundDriver* driver, Voice* first, Voice* candidate)
{
    float bestDistSq = 0.0f;
    Voice3D* best = 0;
    for (Voice3D* voice = SoundGroup__CastToVoice3D(self, SoundGroup__NextReclaimCandidate(self, first)); voice;
         voice = SoundGroup__CastToVoice3D(self, SoundGroup__NextReclaimCandidateAfter(self, voice))) {
        float distSq = driver->ListenerDistanceSq((Vec3f*)Voice3D__GetWorldPosition(voice));
        if (VoiceReclaim__IsFarther(self, voice, distSq, best, bestDistSq)) {
            bestDistSq = distSq;
            best = voice;
        }
    }
    if (!candidate) return best;
    float distSq = driver->ListenerDistanceSq((Vec3f*)Voice3D__GetWorldPosition(SoundGroup__CastToVoice3D(self, candidate)));
    if (VoiceReclaim__IsFarther(self, best, bestDistSq, candidate, distSq)) return best;
    return 0;
}

// Whether a is farther away than b; true without a b.
extern "C" int VoiceReclaim__IsFarther(VoiceReclaim* self, Voice* a, float distSqA, Voice* b, float distSqB)
{
    if (!b) return 1;
    return distSqA > distSqB;
}
