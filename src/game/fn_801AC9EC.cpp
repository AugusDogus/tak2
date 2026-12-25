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
int OSReceiveMessage(void*, void*, int);      // out a2=1   OSReceiveMessage
void fn_801ACBC8(System*, int, int, int);  // system event
int DVD__MapStatusToFileError(int, int);               // drive status -> message code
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
        if (OSReceiveMessage(s->queue, &msg, 0)) fn_801ACBC8(s, msg[0], msg[1], msg[2]);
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
        lbl_804055C8 = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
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
