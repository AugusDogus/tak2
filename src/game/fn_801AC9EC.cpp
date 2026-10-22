#include "port/types.h"
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:6 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_AFTER=PADRead#2:a1+0=0x16000000 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=0
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:6 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_AFTER=PADRead#2:a1+0=0x16000000 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000 PPC_RET=fn_8019AB50=1,fn_801B97B0=5,OSGetResetButtonState=0,DVDCheckDisk=1
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:8 PPC_POKE=a1+0x32c=0,a1+8=1 PPC_AFTER=PADRead#2:a1+0=0x16000000;PADRead#4:a1+0xfffffcdc=0 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000/13000/14000/15000/16000 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=1
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:8 PPC_POKE=a1+0x32c=0,a1+8=1 PPC_AFTER=PADRead#2:a1+0=0x16000000;PADRead#4:a1+0xfffffcdc=0 PPC_RETSEQ=fn_801BC6C4=0/1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000/13000/14000/15000/16000 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=0
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:6 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_RETSEQ=fn_801BC6C4=0/100/200/300/400/500/600/700/800/900/1000/1100/1200,OSGetResetButtonState=1/1/0/0/1/0 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,DVDCheckDisk=1
// ppcdiff-run: PPC_STOPCALL=VIWaitForRetrace:9 PPC_POKE=a1+0x32c=0,a1+8=0 PPC_AFTER=PADRead#3:a1+0=0x16000000;PADRead#6:a1+0=0x06000000 PPC_RETSEQ=fn_801BC6C4=0/300/600/900/1200/1500/1800/2100/2400/2700/3000/3300/3600/3900/4200/4500/4800/5100/5400 PPC_RET=fn_8019AB50=0,fn_801B97B0=0,OSGetResetButtonState=0,DVDCheckDisk=0
// ppcdiff-plain: off never returns (the runs stop both sides at the N-th retrace wait); with the pad combo down on the first pass the original reads its hold counter uninitialised
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern S32 lbl_804055C8;                 // disc message code
void VIWaitForRetrace(void);
int PADRead(void*);
int DVDGetDriveStatus(void);
int DVDCheckDisk(void);
int OSGetResetButtonState(void);
int fn_8019AB50(void*, void*, int);      // out a2=1   OSReceiveMessage
void fn_801ACBC8(char*, S32, S32, S32);  // system event
int fn_801B97B0(int, int);               // drive status -> message code
unsigned fn_801BC6C4(void);              // milliseconds
}
// System thread (s): once per retrace it forwards queued messages (+0x35c) to fn_801ACBC8, reads the pads into
// +0x32c, tracks the reset combo of pad 0 (buttons 0x1600; it only counts after 500 ms without it, and fires
// after 750 ms held), publishes the disc message code and blanks the pad data while a disc message is up, and
// watches the reset button (fires on release). A fired reset is event 0 (1 when the disc is not in), or stays
// pending while +8 blocks it. Never returns.
// The original leaves the hold counter uninitialised (it is only meaningful after a pass without the combo).
extern "C" void fn_801AC9EC(char* s)
{
    S32 wasReset = 0;
    U32 last = fn_801BC6C4();
    S32 pending = 0;
    S32 grace = 500;
    U32 held = 0;
    for (;;) {
        VIWaitForRetrace();
        PORT_TEMP0(GP(S32), msg);
        if (fn_8019AB50(s + 0x35c, &msg, 0) != 0) fn_801ACBC8(s, msg[0], msg[1], msg[2]);
        U32 now = fn_801BC6C4();
        S32 dt = (S32)(now - last);
        last = now;
        PADRead(s + 0x32c);
        if ((F(U16, s, 0x32c) & 0x1600) == 0x1600) {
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
        S32 st = fn_801B97B0(DVDGetDriveStatus(), 0);
        lbl_804055C8 = st;
        if (st != 0) {
            for (int i = 0; i < 4; i++) {
                char* p = s + 0x32c + i * 0xc;
                F(U8, p, 2) = 0; F(U8, p, 3) = 0; F(U8, p, 4) = 0; F(U8, p, 5) = 0;
                F(U16, p, 0) = 0;
                F(U8, p, 6) = 0; F(U8, p, 7) = 0; F(U8, p, 8) = 0; F(U8, p, 9) = 0;
            }
        }
        S32 reset = OSGetResetButtonState() != 0;
        if (pending == 0) {
            if ((reset == 0 && wasReset != 0) || held > 0x2ed) {
                if (F(S32, s, 8) != 0) pending = 1;
                else if (DVDCheckDisk() == 0) fn_801ACBC8(s, 1, 0, 0);
                else fn_801ACBC8(s, 0, 0, 0);
            }
        } else if (F(S32, s, 8) == 0) {
            if (DVDCheckDisk() != 0) fn_801ACBC8(s, 0, 0, 0);
            else fn_801ACBC8(s, 1, 0, 0);
        }
        wasReset = reset;
    }
}
