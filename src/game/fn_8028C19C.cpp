#include "port/types.h"
#include "game/alloc.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memcpy(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
#endif
extern "C" {
struct Rec { S32 a, b; char pad[0xc0]; };
struct Emit { S32 a, b; char pad[0x108]; };
struct Event { char pad[0x70]; };
struct IList { GP(Rec) head; GP(Rec) tail; S32 count; S32 links; };
struct List { GP(char) head; GP(char) tail; S32 count; };
char* MemAlloc(int, int);
void fn_801B7878(IList*, int, int);
void fn_801B7890(IList*, void*, int, int);
void fn_801BBAB8(List*, int);
void SList__LinkArray(List*, void*, int, int);
}
struct Ring {
    GP(void) data;
    S32 count, cap, grow, clear, owns;
    int Reserve(int n)
    {
        if (n <= cap) return 1;
        void* p = operator new(n * 8);
        if (!p) return 0;
        if (data) {
            memcpy(p, data, count * 8);
            operator delete(data);
        }
        data = p;
        cap = n;
        if (clear) memset(p, 0, n * 8);
        return 1;
    }
    Ring(int n = 0)
    {
        data = 0; count = 0; cap = 0; grow = 8; clear = 0; owns = 0;
        Reserve(n);
    }
};
struct Mgr {
    S32 nRec;                    // +0x000
    S32 nEmit;                   // +0x004
    S32 nEvent;                  // +0x008
    GP(Rec) recs;                // +0x00c
    IList freeRecs;              // +0x010
    IList active[20];            // +0x020
    IList timed[20];             // +0x160
    char pad2a0[0x430 - 0x2a0];
    GP(Emit) emits;              // +0x430
    List freeEmits;              // +0x434
    List usedEmits;              // +0x440
    GP(Event) events;            // +0x44c
    List freeEvents;             // +0x450
    List usedEvents;             // +0x45c
    GP(GP(Rec)) order;           // +0x468
    char pad46c[0x480 - 0x46c];
    S32 slots[20];               // +0x480
    S32 state[20];               // +0x4d0
    char pad520[4];
    S32 w524;
    S16 h528;
    S32 enabled, w530, paused;   // +0x52c
    char pad538[0x540 - 0x538];
    GP(Ring) rings[5];           // +0x540
    S32 sizes[5];                // +0x554
    char pad568[0x60c - 0x568];
};
extern "C" {
extern Mgr gParticleSystem;
extern S32 lbl_803D6F44[5];
}
// Initialises the particle manager: record, emitter and event pools, group lists and rings.
extern "C" int fn_8028C19C(int nRec, int nEmit, int nEvent)
{
    int i;
    memset(&gParticleSystem, 0, sizeof(Mgr));
    for (i = 0; i < 5; i++) lbl_803D6F44[i] = 0;
    for (i = 0; i < 20; i++) {
        gParticleSystem.slots[i] = 0;
        gParticleSystem.state[i] = 0;
    }
    gParticleSystem.h528 = -0x7000;
    gParticleSystem.w524 = 0;
    gParticleSystem.rings[0] = new Ring;
    gParticleSystem.rings[1] = new Ring;
    gParticleSystem.rings[2] = new Ring;
    gParticleSystem.rings[3] = new Ring;
    gParticleSystem.rings[4] = new Ring;
    gParticleSystem.sizes[0] = 0;
    gParticleSystem.sizes[1] = 0;
    gParticleSystem.sizes[2] = 0;
    gParticleSystem.sizes[3] = 0;
    gParticleSystem.sizes[4] = 0;
    if (!nRec) return 1;
    gParticleSystem.nRec = nRec;
    gParticleSystem.recs = (Rec*)MemAlloc(nRec * sizeof(Rec), 8);
    fn_801B7878(&gParticleSystem.freeRecs, 0xc4, 0xc0);
    fn_801B7890(&gParticleSystem.freeRecs, gParticleSystem.recs, gParticleSystem.nRec, sizeof(Rec));
    for (i = 0; i < 20; i++) {
        fn_801B7878(&gParticleSystem.active[i], 0xc4, 0xc0);
        fn_801B7878(&gParticleSystem.timed[i], 0xc4, 0xc0);
    }
    gParticleSystem.nEmit = nEmit;
    gParticleSystem.emits = (Emit*)MemAlloc(nEmit * sizeof(Emit), 8);
    fn_801BBAB8(&gParticleSystem.freeEmits, 0xb4);
    SList__LinkArray(&gParticleSystem.freeEmits, gParticleSystem.emits, gParticleSystem.nEmit, sizeof(Emit));
    fn_801BBAB8(&gParticleSystem.usedEmits, 0xb4);
    gParticleSystem.nEvent = nEvent;
    gParticleSystem.events = (Event*)MemAlloc(nEvent * sizeof(Event), 8);
    fn_801BBAB8(&gParticleSystem.freeEvents, 0);
    SList__LinkArray(&gParticleSystem.freeEvents, gParticleSystem.events, gParticleSystem.nEvent, sizeof(Event));
    fn_801BBAB8(&gParticleSystem.usedEvents, 0);
    gParticleSystem.order = (GP(Rec)*)MemAlloc(gParticleSystem.nRec * 4, 8);
    Rec* r = gParticleSystem.recs;
    for (i = 0; i < gParticleSystem.nRec; i++, r++) {
        r->b = 0;
        r->a = 0;
    }
    Emit* e = gParticleSystem.emits;
    for (i = 0; i < gParticleSystem.nEmit; i++, e++) {
        e->b = 0;
        e->a = 0;
    }
    gParticleSystem.enabled = 1;
    gParticleSystem.w530 = 0;
    gParticleSystem.paused = 0;
    return 1;
}
