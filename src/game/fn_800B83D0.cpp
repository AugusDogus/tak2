#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_800B557C(char*);
void fn_800B6808(char*, int);            // set action
void SfxLoop_Stop(char*);                 // stop a sound handle
int ParticleEmitter_Kill(void*);                 // stop an attached effect
void fn_800B86BC(char*);
void fn_800B8B74(char*);
void fn_800B8D04(char*);
void fn_800B9568(char*);
void fn_800BB200(char*);
void fn_800BCB3C(char*);
void fn_800BF8B8(char*);
void fn_800BF8DC(char*);
void fn_800BF934(char*);
void fn_800C018C(char*);
void fn_800C1BE0(char*);
void fn_800C1FAC(char*);
void fn_800C5FA4(char*);
void fn_800C8F94(char*);
void fn_800C9640(char*);
void fn_800C98EC(char*);
void fn_800CA758(char*);
void fn_800CAAE4(char*);
void fn_800CAE1C(char*);
void fn_800CB088(char*);
void fn_800CD408(char*);
void fn_800CD45C(char*);
void fn_800CD6BC(char*);
void fn_800CD780(char*);
void fn_800CDEB0(char*);
void fn_800D07BC(char*);
void fn_800D0880(char*);
}
// Enemy state tick dispatcher (p+0x928 = state, p+0x934 = action phase; nothing happens in phase 2). A pending
// change to state 0x1a first clears the busy flag (unless coming from state 5 or p+0x500 is clear), stops the
// attached effect p+0x8dc (kept for body type 0xb leaving state 5) and the sound p+0x8e8. After the common
// fn_800B557C the state's own tick runs; state 29 sets p+0x96c and action 2.
extern "C" void fn_800B83D0(char* p)
{
    if (F(S32, p, 0x934) == 2)
        return;
    if (F(S32, p, 0x92c) == 0x1a) {
        if (F(S32, p, 0x928) != 5 && F(S32, p, 0x500) != 0)
            F(S32, p, 0x24c) = 0;
        if (F(GP(void), p, 0x8dc) != 0 && !(F(S32, p, 0x824) == 0xb && F(S32, p, 0x928) == 5)) {
            ParticleEmitter_Kill(F(GP(void), p, 0x8dc));
            F(S32, p, 0x8dc) = 0;
        }
        if (F(S32, p, 0x8e8) != 0)
            SfxLoop_Stop(p + 0x8e8);
    }
    fn_800B557C(p);
    switch (F(S32, p, 0x928)) {
    case 0:
        fn_800B8D04(p);
        break;
    case 1:
        fn_800B9568(p);
        break;
    case 2:
        fn_800BB200(p);
        break;
    case 7:
        fn_800BCB3C(p);
        break;
    case 8:
        fn_800BF8B8(p);
        break;
    case 10:
        fn_800BF8DC(p);
        break;
    case 9:
        fn_800BF934(p);
        break;
    case 3:
        fn_800C018C(p);
        break;
    case 15:
        fn_800C1BE0(p);
        break;
    case 4:
        fn_800C1FAC(p);
        break;
    case 5:
        fn_800C5FA4(p);
        break;
    case 6:
        fn_800C8F94(p);
        break;
    case 12:
        fn_800C9640(p);
        break;
    case 13:
    case 30:
        fn_800C98EC(p);
        break;
    case 14:
        fn_800CA758(p);
        break;
    case 24:
        fn_800CAAE4(p);
        break;
    case 25:
        fn_800CAE1C(p);
        break;
    case 16:
    case 17:
        fn_800CB088(p);
        break;
    case 18:
        fn_800CD408(p);
        break;
    case 19:
        fn_800CD45C(p);
        break;
    case 20:
        fn_800B8B74(p);
        break;
    case 21:
        fn_800B86BC(p);
        break;
    case 22:
        fn_800CD6BC(p);
        break;
    case 23:
        fn_800CD780(p);
        break;
    case 26:
        fn_800CDEB0(p);
        break;
    case 27:
        fn_800D07BC(p);
        break;
    case 28:
        fn_800D0880(p);
        break;
    case 29:
        F(S32, p, 0x96c) = 1;
        fn_800B6808(p, 2);
        break;
    default:
        break;
    }
}
