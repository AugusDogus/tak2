#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8036D838[], lbl_8036D958[], lbl_8036D940[], lbl_8036D928[];   // vtables
extern S32 lbl_8036327C[2], lbl_80363284[2], lbl_8036328C[2], lbl_80363294[2];  // member-function descriptors
extern S32 lbl_8036329C[2];
extern char lbl_803632A4[];              // "ComputeSmoothTransition"
extern S32 lbl_803632BC[2];
extern char lbl_803632C4[];              // "SmoothTransition"
extern S32 lbl_803632D8[2];
extern char lbl_803632E0[];              // "SmoothTransitionFinish"
extern S32 lbl_803632F8[2];
extern char lbl_80363300[];              // "SetPickupObjectVisibility"
extern S32 lbl_8036331C[2];
extern char lbl_80363324[];              // "ShowPlaceObject"
extern S32 lbl_80363334[2];
extern char lbl_8036333C[];              // "DoActionPickup"
extern S32 lbl_8036334C[2];
extern char lbl_80363354[];              // "PickupObject"
extern S32 lbl_80363364[2];
extern char lbl_8036336C[];              // "SetCamera"
extern S32 lbl_80363378[2];
extern char lbl_80363380[];              // "GremlinAttack"
extern S32 lbl_80363390[2];
extern char lbl_80363398[];              // "StumbleToTarget"
void fn_80119EA8(char*);
void fn_80115048(char*, char*, char*, int);   // register a named handler
}
// Callback record: vtable, object, member-function descriptor (two words).
static inline void Item(char* it, char* vt, char* obj, const S32* d)
{
    F(GP(char), it, 0) = vt;
    F(S32, it, 8) = d[0];
    F(S32, it, 0xc) = d[1];
    F(GP(char), it, 4) = obj;
}
static inline void Bind(char* p, char* it, const S32* d, char* name)
{
    F(GP(char), it, 4) = p;
    F(S32, it, 8) = d[0];
    F(S32, it, 0xc) = d[1];
    fn_80115048(F(GP(char), p, 0), it, name, 0);
}
// Player state object constructor (owner at +0, argument at +0x11c): four fixed callbacks at +8..+0x38, a sub-object
// at +0x120 and ten named handlers at +0x48..+0xd8 registered with the owner.
extern "C" char* fn_80146904(char* p, char* owner, S32 arg)
{
    F(GP(char), p, 0) = owner;
    F(GP(char), p, 4) = lbl_8036D838;
    Item(p + 0x08, lbl_8036D958, p, lbl_8036327C);
    Item(p + 0x18, lbl_8036D958, p, lbl_80363284);
    Item(p + 0x28, lbl_8036D958, p, lbl_8036328C);
    Item(p + 0x38, lbl_8036D940, p, lbl_80363294);
    for (int k = 0; k < 10; k++) {
        char* it = p + 0x48 + k * 0x10;
        F(GP(char), it, 0) = lbl_8036D928;
        F(S32, it, 8) = 0;
        F(S32, it, 0xc) = 0;
        F(GP(char), it, 4) = 0;
    }
    F(S32, p, 0x11c) = arg;
    fn_80119EA8(p + 0x120);
    F(S32, p, 0xf8) = 0;
    F(S32, p, 0xf4) = 0;
    Bind(p, p + 0x48, lbl_8036329C, lbl_803632A4);
    Bind(p, p + 0x58, lbl_803632BC, lbl_803632C4);
    Bind(p, p + 0x68, lbl_803632D8, lbl_803632E0);
    Bind(p, p + 0x78, lbl_803632F8, lbl_80363300);
    Bind(p, p + 0x88, lbl_8036331C, lbl_80363324);
    Bind(p, p + 0x98, lbl_80363334, lbl_8036333C);
    Bind(p, p + 0xa8, lbl_8036334C, lbl_80363354);
    Bind(p, p + 0xb8, lbl_80363364, lbl_8036336C);
    Bind(p, p + 0xc8, lbl_80363378, lbl_80363380);
    Bind(p, p + 0xd8, lbl_80363390, lbl_80363398);
    return p;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000
