// The policies by which a sound group without a free channel chooses the voice that loses its own.
#include "game/functions.h"
#include "game/sound.h"

VoiceReclaimNone gVoiceReclaimNone;
VoiceReclaimFirst gVoiceReclaimFirst;
VoiceReclaimRandom gVoiceReclaimRandom;
VoiceReclaimQuietest gVoiceReclaimQuietest;
VoiceReclaimFarthest gVoiceReclaimFarthest;

VoiceReclaim* gVoiceReclaimPolicies[5] = {
    &gVoiceReclaimNone, &gVoiceReclaimFirst, &gVoiceReclaimRandom, &gVoiceReclaimQuietest, &gVoiceReclaimFarthest,
};

// The object of a policy (VoiceReclaimPolicy).
extern "C" VoiceReclaim* VoiceReclaim__Get(int policy) { return gVoiceReclaimPolicies[policy]; }

// The first voice from this one on that has a channel and is not locked.
extern "C" Voice* VoiceReclaim__NextCandidate(VoiceReclaim* self, Voice* voice)
{
    for (; voice; voice = voice->next)
        if (Voice__HasChannel(voice) && !Voice__IsLocked(voice)) break;
    return voice;
}

// The next candidate after this voice.
extern "C" Voice* VoiceReclaim__NextCandidateAfter(VoiceReclaim* self, Voice* voice)
{
    Voice* next;
    if (voice) next = VoiceReclaim__NextCandidate(self, voice->next);
    else next = 0;
    return next;
}

extern "C" Voice3D* VoiceReclaim__CastToVoice3D(VoiceReclaim* self, Voice* voice)
{
    return voice ? (voice->GetKind() == kSound3D ? (Voice3D*)voice : 0) : 0;
}

extern "C" int VoiceReclaim__CountCandidates(VoiceReclaim* self, Voice* first)
{
    int count = 0;
    for (Voice* voice = VoiceReclaim__NextCandidate(self, first); voice; voice = VoiceReclaim__NextCandidateAfter(self, voice)) count++;
    return count;
}

Voice* VoiceReclaimNone::Pick(SoundDriver* driver, Voice* first, Voice* candidate) { return 0; }

// The first voice that can lose its channel, unless the candidate comes before it.
Voice* VoiceReclaimFirst::Pick(SoundDriver* driver, Voice* first, Voice* candidate)
{
    Voice* found = VoiceReclaim__NextCandidate(this, first);
    for (Voice* voice = first; voice; voice = voice->next) {
        if (voice == candidate) return 0;
        if (voice == found) return voice;
    }
    return 0;
}

Voice* VoiceReclaimRandom::Pick(SoundDriver* driver, Voice* first, Voice* candidate)
{
    int count = VoiceReclaim__CountCandidates(this, first);
    if (count != 0) {
        int n = rand() % count;
        for (Voice* voice = VoiceReclaim__NextCandidate(this, first); voice; voice = VoiceReclaim__NextCandidateAfter(this, voice))
            if (n-- == 0) return voice;
    }
    return 0;
}

// The quietest voice, if it is quieter than the candidate.
Voice* VoiceReclaimQuietest::Pick(SoundDriver* driver, Voice* first, Voice* candidate)
{
    Voice* best = VoiceReclaim__NextCandidate(this, first);
    for (Voice* voice = VoiceReclaim__NextCandidateAfter(this, best); voice; voice = VoiceReclaim__NextCandidateAfter(this, voice))
        if (VoiceReclaim__IsQuieter(this, voice, best)) best = voice;
    if (!candidate || VoiceReclaim__IsQuieter(this, best, candidate)) return best;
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

// The 3D voice farthest from its nearest listener, if it is farther away than the candidate.
Voice* VoiceReclaimFarthest::Pick(SoundDriver* driver, Voice* first, Voice* candidate)
{
    float bestDistSq = 0.0f;
    Voice3D* best = 0;
    for (Voice3D* voice = VoiceReclaim__CastToVoice3D(this, VoiceReclaim__NextCandidate(this, first)); voice;
         voice = VoiceReclaim__CastToVoice3D(this, VoiceReclaim__NextCandidateAfter(this, voice))) {
        float distSq = driver->ListenerDistanceSq(Voice3D__GetWorldPosition(voice));
        if (VoiceReclaim__IsFarther(this, voice, distSq, best, bestDistSq)) {
            bestDistSq = distSq;
            best = voice;
        }
    }
    if (!candidate) return best;
    float distSq = driver->ListenerDistanceSq(Voice3D__GetWorldPosition(VoiceReclaim__CastToVoice3D(this, candidate)));
    if (VoiceReclaim__IsFarther(this, best, bestDistSq, candidate, distSq)) return best;
    return 0;
}

// Whether a is farther away than b; true without a b.
extern "C" int VoiceReclaim__IsFarther(VoiceReclaim* self, Voice* a, float distSqA, Voice* b, float distSqB)
{
    if (!b) return 1;
    return distSqA > distSqB;
}
