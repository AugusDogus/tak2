// ppcdiff-run: PPC_RET=fn_801ABE04=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "port/types.h"
extern "C" {
extern U8 lbl_803D6C40[];                 // frames per 1/60 s of the fixed step
unsigned fn_801BC6C4(void);              // milliseconds
}
// Frame clock.
struct Clock {
    S32 frame;            // +0
    U32 now, last, delta; // +4
    U32 stepMs;           // +0x10
    U32 prevMs, ms;
    F32 dt;               // +0x1c
    F32 prevTime, time;
    F32 scaledDt;         // +0x28
    F32 prevScaled, scaled;
    F32 gain, keep;       // +0x34
    S32 mode, shift;      // +0x3c: 0 single step, 1 slow motion, 2 fast motion, 3 normal
    S32 single;           // +0x44 step requested
    U32 maxDelta;         // +0x48
    void Tick()
    {
        now = fn_801BC6C4();
        if (now < last) last = now;
        delta = now - last;
        last = now;
        if (delta > maxDelta) delta = maxDelta;
        switch (mode) {
        case 0:
            stepMs = 0;
            if (single) {
                stepMs = (U32)(lbl_803D6C40[0] * 16.666668f);
                single = 0;
            }
            break;
        case 1: stepMs = delta >> shift; break;
        case 2: stepMs = delta << shift; break;
        default: stepMs = delta; break;
        }
        prevMs = ms;
        ms += stepMs;
        dt = stepMs * 0.001f;
        prevTime = time;
        time += dt;
        scaledDt = gain * dt + keep * scaledDt;
        prevScaled = scaled;
        scaled += scaledDt;
        frame++;
    }
};
struct Pad {
    char pad0[0x68];
    S32 aHeld, aCount, bHeld, bCount;    // +0x68
    int A()
    {
        int r = 0;
        if (!aHeld) r = aCount == 1;
        return r;
    }
    int B()
    {
        int r = 0;
        if (!bHeld) r = bCount == 1;
        return r;
    }
};
struct Screen {
    virtual void s0();
    virtual void s1();
    virtual int Update();
};
struct App {
    GP(Screen) cur;
    GP(Screen) next;
    S32 m8, quit;                        // +0xc
    S32 state;                           // +0x10
    char pad14[0xa4 - 0x14];
    GP(Pad) pad;                         // +0xa4
};
extern "C" {
extern Clock lbl_803D525C;
void fn_801AB624(App*);
void fn_801ABE60(App*);
int fn_801ABE04(App*, Screen*);
}
// One frame of the application: advance the demo playback, tick the clock, update the current screen (ended when it
// is done or on quit) and start the next one. Returns 0 when no screen is left.
extern "C" int fn_801AB854(App* o)
{
    if (o->cur) {
        if (o->state == 2) {
            if (o->pad->A() || o->pad->B()) o->state = 4;
            else fn_801AB624(o);
            lbl_803D525C.Tick();
        } else {
            lbl_803D525C.Tick();
        }
        if (!o->cur->Update() || o->quit) fn_801ABE60(o);
    } else {
        lbl_803D525C.Tick();
    }
    if (!o->cur && o->next && !o->quit) {
        if (!fn_801ABE04(o, o->next)) return 0;
        o->next = 0;
    }
    return o->cur != 0;
}
