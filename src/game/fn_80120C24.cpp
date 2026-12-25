#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int fn_8012A234(char*);                  // vehicle has a motion driver
char* CAvatar_GetMount(char*);                // the vehicle's motion driver
void fn_8023BDC4(char*, int, float);     // set animation speed
int ts_GetCurrentScript(char*, int);             // model property (kind in bits 8-15)
void fn_802B01AC(char*, float);          // set a bone-controller rate
}
// Owns .rodata 0x80360824-0x8036082C (0.15, 1/6): the literals are used only here.
// Boat ride speed update: with the vehicle (+0xf0) active, before the ride starts (+0x190) the driver's speed
// (+0x4dc) is set from the stored speed (+0x174); during the ride a kind 0x2a boat's paddle animation runs at the
// paddle speed (+0x188, eased 15% a frame towards the target +0x18c), the stored speed follows the driver and the
// two paddle controllers turn at a sixth of it.
extern "C" void fn_80120C24(char* c)
{
    if (F(S32, F(GP(char), c, 0xf0), 0x538) == 0) return;
    if (F(S32, c, 0x190) == 0) {
        if (fn_8012A234(F(GP(char), c, 0xf0))) F(F32, CAvatar_GetMount(F(GP(char), c, 0xf0)), 0x4dc) = F(F32, c, 0x174);
        return;
    }
    if ((ts_GetCurrentScript(F(GP(char), F(GP(char), c, 0), 0x80), 0) & 0xff00) == 0x2a00) {
        fn_8023BDC4(F(GP(char), F(GP(char), c, 0xf0), 0), 0, F(F32, c, 0x188));
        float cur = F(F32, c, 0x188);
        float tgt = F(F32, c, 0x18c);
        if (cur != tgt) F(F32, c, 0x188) = (tgt - cur) * 0.15f + cur;
    }
    if (fn_8012A234(F(GP(char), c, 0xf0))) F(F32, c, 0x174) = F(F32, CAvatar_GetMount(F(GP(char), c, 0xf0)), 0x4dc);
    if ((ts_GetCurrentScript(F(GP(char), F(GP(char), c, 0), 0x80), 0) & 0xff00) == 0x2a00) {
        fn_802B01AC(F(GP(char), F(GP(char), F(GP(char), c, 0xf0), 0), 0x80) + 0x108, F(F32, c, 0x174) * 0.166666672f);
        fn_802B01AC(F(GP(char), F(GP(char), F(GP(char), c, 0xf0), 0), 0x80) + 0x11c, F(F32, c, 0x174) * 0.166666672f);
    }
}
