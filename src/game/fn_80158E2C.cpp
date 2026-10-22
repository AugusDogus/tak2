// ppcdiff-run: --sane PPC_ARGS=a2=0xa7 PPC_POKE=a1+0x11c=0
// ppcdiff-run: --sane PPC_ARGS=a2=0xa8
// ppcdiff-run: --sane PPC_ARGS=a2=0xaa
// ppcdiff-run: --sane PPC_ARGS=a2=0xa9
// ppcdiff-run: --sane PPC_ARGS=a2=0xab,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=1,a3+0=0,a1+0x128=0xc1200000 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: --sane PPC_ARGS=a2=0xab,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=1,a3+0=0,a1+0x128=0xc1600000 PPC_RET=fn_802ABAD4=1
// ppcdiff-run: --sane PPC_ARGS=a2=0xab,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=1,a3+0=0,a1+0x128=0xc0000000 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: --sane PPC_ARGS=a2=0xab,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=1,a3+0=5
// ppcdiff-run: --sane PPC_ARGS=a2=0xac,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=1
// ppcdiff-run: --sane PPC_ARGS=a2=0xab,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0xab,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=1,a3+0=0 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a2=0xab,a4=0x92000000 PPC_POKE=a1+0x114=0x92000000,a1+0x11c=1,a3+0=0 PPC_RET=fn_802ABAD4=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int fn_802ABAD4(char*, int, const char*);     // model int property
}
// Bounce tracker messages: 0xa7..0xaa from a sender start a bounce phase (1..4; 0xa7 records the sender's
// vertical speed at +0x68 of the owner's +0 object), a later message from the same sender is recorded at +0x118;
// 0xab with a zero argument grades the landing by the recorded fall speed (0 soft, 1 medium below -9, 2 hard
// below -14), cleared when the sender's model has the bNoHighBounce property.
// The unit owns .rodata 0x80364888-0x803648B0: the dead -1000 before the pool keeps its 8-byte alignment, then
// "bNoHighBounce" and the doubles -9 / -14 in first-use order.
extern "C" const float lbl_80364888[1] __attribute__((section(".rodata"))) = { -1000.0f };
static inline U32 Id(S32 msg) { return (U16)msg; }   // message id: low half of the message word
extern "C" void fn_80158E2C(char* c, S32 msg, S32* arg, char* sender)
{
    switch (Id(msg)) {
    case 0xa7 ... 0xaa:
        F(GP(char), c, 0x114) = sender;
        switch (Id(msg)) {
        case 0xa7:
            F(F32, c, 0x128) = F(F32, F(GP(char), c, 0), 0x68);
            F(S32, c, 0x11c) = 1;
            break;
        case 0xa8: F(S32, c, 0x11c) = 2; break;
        case 0xa9: F(S32, c, 0x11c) = 3; break;
        case 0xaa: F(S32, c, 0x11c) = 4; break;
        }
        break;
    default:
        bool active = true;
        if (F(S32, c, 0x11c) == 0) active = false;
        if (active && sender == F(GP(char), c, 0x114)) {
            F(S32, c, 0x118) = msg;
            if (Id(msg) == 0xab) {
                S32 v = *arg;
                F(S32, c, 0x120) = v;
                if (v == 0) {
                    float fy = F(F32, c, 0x128);
                    if (!(fy <= -9.0)) F(S32, c, 0x12c) = v;
                    else if (!(fy <= -14.0)) F(S32, c, 0x12c) = 1;
                    else F(S32, c, 0x12c) = 2;
                    if (fn_802ABAD4(F(GP(char), F(GP(char), c, 0x114), 0x80), 3, "bNoHighBounce")) F(S32, c, 0x12c) = 0;
                }
            }
        }
        break;
    }
}
