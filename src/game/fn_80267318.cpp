// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int SoundGroup__CountReclaimCandidates(void*, int);
int rand(void);
int fn_802671CC(void*, int);
int SoundGroup__NextReclaimCandidate(void*, int);
}
// Picks a random node of the search results.
extern "C" void *VoiceReclaim__PickRandom(void *arg0, int arg1, int arg2) {
    int count;
    int n;
    int cand;
    count = SoundGroup__CountReclaimCandidates(arg0, arg2);
    if (count != 0) {
        n = rand() % count;
        cand = SoundGroup__NextReclaimCandidate(arg0, arg2);
        while (cand != 0) {
            n -= 1;
            if (n + 1 == 0) {
                return (void*) cand;
            }
            cand = fn_802671CC(arg0, cand);
        }
    }
    return 0;
}
