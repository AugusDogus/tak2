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
char* fn_801BA0CC(int, int);
void fn_801B7878(IList*, int, int);
void fn_801B7890(IList*, void*, int, int);
void fn_801BBAB8(List*, int);
void fn_801BBACC(List*, void*, int, int);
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
extern Mgr lbl_803D62B4;
extern S32 lbl_803D6F44[5];
}
// Initialises the particle manager: record, emitter and event pools, group lists and rings.
extern "C" int fn_8028C19C(int nRec, int nEmit, int nEvent)
{
    int i;
    memset(&lbl_803D62B4, 0, sizeof(Mgr));
    for (i = 0; i < 5; i++) lbl_803D6F44[i] = 0;
    for (i = 0; i < 20; i++) {
        lbl_803D62B4.slots[i] = 0;
        lbl_803D62B4.state[i] = 0;
    }
    lbl_803D62B4.h528 = -0x7000;
    lbl_803D62B4.w524 = 0;
    lbl_803D62B4.rings[0] = new Ring;
    lbl_803D62B4.rings[1] = new Ring;
    lbl_803D62B4.rings[2] = new Ring;
    lbl_803D62B4.rings[3] = new Ring;
    lbl_803D62B4.rings[4] = new Ring;
    lbl_803D62B4.sizes[0] = 0;
    lbl_803D62B4.sizes[1] = 0;
    lbl_803D62B4.sizes[2] = 0;
    lbl_803D62B4.sizes[3] = 0;
    lbl_803D62B4.sizes[4] = 0;
    if (!nRec) return 1;
    lbl_803D62B4.nRec = nRec;
    lbl_803D62B4.recs = (Rec*)fn_801BA0CC(nRec * sizeof(Rec), 8);
    fn_801B7878(&lbl_803D62B4.freeRecs, 0xc4, 0xc0);
    fn_801B7890(&lbl_803D62B4.freeRecs, lbl_803D62B4.recs, lbl_803D62B4.nRec, sizeof(Rec));
    for (i = 0; i < 20; i++) {
        fn_801B7878(&lbl_803D62B4.active[i], 0xc4, 0xc0);
        fn_801B7878(&lbl_803D62B4.timed[i], 0xc4, 0xc0);
    }
    lbl_803D62B4.nEmit = nEmit;
    lbl_803D62B4.emits = (Emit*)fn_801BA0CC(nEmit * sizeof(Emit), 8);
    fn_801BBAB8(&lbl_803D62B4.freeEmits, 0xb4);
    fn_801BBACC(&lbl_803D62B4.freeEmits, lbl_803D62B4.emits, lbl_803D62B4.nEmit, sizeof(Emit));
    fn_801BBAB8(&lbl_803D62B4.usedEmits, 0xb4);
    lbl_803D62B4.nEvent = nEvent;
    lbl_803D62B4.events = (Event*)fn_801BA0CC(nEvent * sizeof(Event), 8);
    fn_801BBAB8(&lbl_803D62B4.freeEvents, 0);
    fn_801BBACC(&lbl_803D62B4.freeEvents, lbl_803D62B4.events, lbl_803D62B4.nEvent, sizeof(Event));
    fn_801BBAB8(&lbl_803D62B4.usedEvents, 0);
    lbl_803D62B4.order = (GP(Rec)*)fn_801BA0CC(lbl_803D62B4.nRec * 4, 8);
    Rec* r = lbl_803D62B4.recs;
    for (i = 0; i < lbl_803D62B4.nRec; i++, r++) {
        r->b = 0;
        r->a = 0;
    }
    Emit* e = lbl_803D62B4.emits;
    for (i = 0; i < lbl_803D62B4.nEmit; i++, e++) {
        e->b = 0;
        e->a = 0;
    }
    lbl_803D62B4.enabled = 1;
    lbl_803D62B4.w530 = 0;
    lbl_803D62B4.paused = 0;
    return 1;
}
