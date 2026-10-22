// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803C5D8C[];              // class id
extern char lbl_80367808[], lbl_803677E8[], lbl_80367718[], lbl_803678C8[];   // vtables of this class
extern char lbl_803D5340[];              // message hub
extern char* const lbl_8040594C;
char* fn_80086240(char* v, char* owner);         // inventory constructor
void fn_800E1F78(char* o, int unused, int cfg, int owner, F32* pos, int rider, float yaw);
void fn_800E84FC(char*);
void fn_80184254(char*);                 // wheel constructor
void fn_801AEEB4(char*, void*);          // base constructor
void fn_801CA3F4(char*);
void fn_801CA53C(char*, char*, int);     // listen for messages
void fn_801FCE74(void* p);
void* fn_802E8268(char* a, char* b, char* pos, char* rot, int c, int d, int e, float x, float f2, float f3, float f4,
                  float f5, float f6);
void fn_802E8454(char*, void*, float);
}
// Constructor of a vehicle-like object (o): base part, listener (+0x348), +0x364, vtables, +0x438, the 2 x 2
// wheels (0x8ac bytes each from +0x5c8, pairs 0x1160 apart) with their back pointers, an inventory (+0x2908) and
// cleared state; it is then set up (fn_800E1F78), gets a shadow/ground helper (+0x2acc, registered with scale
// 0.8) and starts listening for messages of class 0x20000. Returns o.
extern "C" char* fn_800E1B18(char* o, int a2, int cfg, int owner, char* h1, char* h2, int rider, F32* pos, float yaw,
                             S32 player)
{
    fn_801AEEB4(o, lbl_803C5D8C);
    fn_801CA3F4(o + 0x348);
    fn_801FCE74(o + 0x364);
    F(GP(char), o, 0x190) = lbl_80367808;
    F(GP(char), o, 0x360) = lbl_803677E8;
    F(GP(char), o, 0x404) = lbl_80367718;
    F(GP(char), o, 0x30) = lbl_803678C8;
    fn_800E84FC(o + 0x438);
    for (int a = 0; a < 2; a++)
        for (int b = 0; b < 2; b++) fn_80184254(o + 0x5c0 + a * 0x1160 + 8 + b * 0x8ac);
    fn_80086240(o + 0x2908, 0);
    F(S32, o, 0x2b78) = 0;
    F(S32, o, 0x2b40) = 0;
    F(S32, o, 0x2adc) = player;
    F(S32, o, 0x434) = 0;
    F(S32, o, 0x28f8) = 0;
    F(S32, o, 0x2bbc) = 0;
    for (int a = 0; a <= 1; a++)
        for (int b = 0; b < 2; b++) F(GP(char), o + 0x5cc + a * 0x1160 + b * 0x8ac, 0x48) = o;
    fn_800E1F78(o, a2, cfg, owner, pos, rider, yaw);
    void* sh = fn_802E8268(h1, h2, o + 0x34, o + 0x40, 0, 0, 0, F(F32, o, 0x568), 1.0f, 10.0f, 25.0f, 0.5f, 0.05f);
    F(GP(void), o, 0x2acc) = sh;
    fn_802E8454(lbl_8040594C, sh, 0.8f);
    fn_801CA53C(lbl_803D5340, o + 0x348, 0x20000);
    F(F32, o, 0x2ae0) = 1.0f;
    return o;
}
