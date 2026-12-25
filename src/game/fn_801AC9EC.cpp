// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:6 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_AFTER=PADRead#2:a1+0=0x16000000 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=0
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:6 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_AFTER=PADRead#2:a1+0=0x16000000 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000 PPC_RET=fn_8019AB50=1,fn_801B97B0=5,OSGetResetButtonState=0,DVDCheckDisk=1
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:8 PPC_POKE=a1+0x32c=0,a1+8=1 PPC_AFTER=PADRead#2:a1+0=0x16000000;PADRead#4:a1+0xfffffcdc=0 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000/13000/14000/15000/16000 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=1
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:8 PPC_POKE=a1+0x32c=0,a1+8=1 PPC_AFTER=PADRead#2:a1+0=0x16000000;PADRead#4:a1+0xfffffcdc=0 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000/13000/14000/15000/16000 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=0
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:6 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_RETSEQ=fn_801BC6C4=0/100/200/300/400/500/600/700/800/900/1000/1100/1200,OSGetResetButtonState=1/1/0/0/1/0 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,DVDCheckDisk=1
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:9 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_AFTER=PADRead#3:a1+0=0x16000000;PADRead#6:a1+0=0x06000000 PPC_RETSEQ=fn_801BC6C4=0/300/600/900/1200/1500/1800/2100/2400/2700/3000/3300/3600/3900/4200/4500/4800/5100/5400 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=0
// ppcdiff-plain: off never returns (the runs stop both sides at the N-th retrace wait); with the pad combo down on the first pass the original reads its hold counter uninitialised
#include "port/types.h"
struct PadData { U16 button; S8 x, y, cx, cy; U8 l, r, a, b; S8 err; char pad; };
struct System {
    char p0[8];
    S32 busy;                // +8: a reset has to wait
    char pc[0x320];
    PadData pads[4];         // +0x32c
    char queue[0x20];        // +0x35c
};
extern "C" {
extern S32 lbl_804055C8;                 // disc message code
void VIWaitForRetrace(void);
int PADRead(PadData*);
int DVDGetDriveStatus(void);
int DVDCheckDisk(void);
int OSGetResetButtonState(void);
int fn_8019AB50(void*, void*, int);      // out a2=1   OSReceiveMessage
void fn_801ACBC8(System*, int, int, int);  // system event
int fn_801B97B0(int, int);               // drive status -> message code
unsigned fn_801BC6C4(void);              // milliseconds
}
// System thread: once per retrace it forwards queued messages to fn_801ACBC8, reads the pads, tracks the reset combo
// of pad 0 (buttons 0x1600; it only counts after 500 ms without it, and fires after 750 ms held), publishes the disc
// message code and blanks the pad data while a disc message is up, and watches the reset button (fires on release).
// A fired reset is event 0 (1 when the disc is not in), or stays pending while `busy` blocks it. Never returns.
// The original leaves the hold counter uninitialised (it is only meaningful after a pass without the combo).
extern "C" void fn_801AC9EC(System* s)
{
    int wasReset = 0;
    unsigned last = fn_801BC6C4();
    int pending = 0;
    int grace = 500;
    unsigned held;
    for (;;) {
        VIWaitForRetrace();
        PORT_TEMP0(GP(S32), msg);
        if (fn_8019AB50(s->queue, &msg, 0)) fn_801ACBC8(s, msg[0], msg[1], msg[2]);
        unsigned now = fn_801BC6C4();
        int dt = now - last;
        last = now;
        PADRead(s->pads);
        if ((s->pads[0].button & 0x1600) == 0x1600) {
            if (grace == 0) held += dt;
        } else {
            if (grace > 0) {
                grace -= dt;
                if (grace < 0) grace = 0;
            } else if (grace < 0) {
                grace += dt;
                if (grace > 0) grace = 0;
            }
            held = 0;
        }
        lbl_804055C8 = fn_801B97B0(DVDGetDriveStatus(), 0);
        if (lbl_804055C8) {
            for (int i = 0; i < 4; i++) {
                s->pads[i].x = 0;
                s->pads[i].y = 0;
                s->pads[i].cx = 0;
                s->pads[i].cy = 0;
                s->pads[i].button = 0;
                s->pads[i].l = 0;
                s->pads[i].r = 0;
                s->pads[i].a = 0;
                s->pads[i].b = 0;
            }
        }
        int reset = OSGetResetButtonState() ? 1 : 0;
        if (!pending) {
            if ((!reset && wasReset) || held > 749) {
                if (s->busy) pending = 1;
                else if (DVDCheckDisk()) fn_801ACBC8(s, 0, 0, 0);
                else fn_801ACBC8(s, 1, 0, 0);
            }
        } else if (!s->busy) {
            if (DVDCheckDisk()) fn_801ACBC8(s, 0, 0, 0);
            else fn_801ACBC8(s, 1, 0, 0);
        }
        wasReset = reset;
    }
}
