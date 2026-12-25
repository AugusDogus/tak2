#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;            // game globals
extern U32 lbl_80405BD8;                 // object flag
extern char lbl_80355AD8[];              // "dart shooter"
extern char lbl_80355AE8[];              // "DartShooter"
extern char lbl_80355AF4[];              // "monkey"
extern char lbl_80352718[];              // "pinz"
extern char lbl_80352710[];              // "needlz"
extern char lbl_80353070[];              // "phoenix"
extern char lbl_80355AFC[];              // "plantmini"
extern char lbl_80355B08[];              // "trap"
extern char lbl_80353B38[];              // "catapult"
extern char lbl_803526D4[];              // "boar"
extern char lbl_80352D18[];              // "guardian"
extern char lbl_80355B10[];              // "tlalocguardian"
extern char lbl_80355B20[];              // "gremlinswim"
extern char lbl_80355B2C[];              // "powercannon"
extern char lbl_80355B38[];              // "gremlin"
extern char lbl_80355B40[];              // "tenticlecannon"
extern char lbl_80355B50[];              // "pitmonster"
extern char lbl_80351D98[];              // "squirrel"
extern char lbl_80350028[];              // "handleft"
int fn_801E4564(char*);                  // base init
int strcasecmp(const char*, const char*);          // strcmp
int strncasecmp(const char* a, const char* b, int n);   // strncmp
void fn_800939A8(char*, int);
void** fn_800939CC(char*, int);
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);   // bone lookup
}
// Creature object initialisation: cleared state and the creature's kind (o+0x77c) from its model name (o+0x1b8:
// dart shooter 9, monkey / catapult / squirrel 1, pinz / needlz 15, phoenix / trap / boar / guardians 13, plantmini
// and gremlin* 8, powercannon 5, tenticlecannon* 26, pitmonster* 27); gremlinswim* and powercannon also register a
// handler (fn_800939A8 / fn_800939CC) and set o+0x784. The "handleft" bone index goes to o+0x7bc.
// typed fields of the pickup: stores to them do not alias the small-data globals, so their loads move up as in the original
struct Pickup { char p0[0x10]; U32 flags; char p14[0x1b8 - 0x14]; char name[0x40]; char p1f8[0x5cc - 0x1f8]; GP(char) target; char p5d0[0x780 - 0x5d0]; S32 w780, w784, w788, w78c, w790; Vec3f vel; S32 w7a0; };
extern "C" S32 fn_80092DFC(char* o)
{
    if (!fn_801E4564(o))
        return 0;
    Pickup* pk = (Pickup*)o;
    pk->flags |= lbl_80405BD8;
    pk->target = gWorld + 0x20;
    pk->w790 = 0;
    pk->w780 = 0;
    pk->w784 = 0;
    pk->vel.Set(0.0f, 0.0f, 0.0f);
    pk->w7a0 = 0;
    if (strcasecmp(pk->name, lbl_80355AD8) == 0 || strcasecmp(pk->name, lbl_80355AE8) == 0)
        F(S32, o, 0x77c) = 9;
    if (strcasecmp(pk->name, lbl_80355AF4) == 0)
        F(S32, o, 0x77c) = 1;
    if (strcasecmp(pk->name, lbl_80352718) == 0) {
        F(S32, o, 0x77c) = 0xf;
    } else if (strcasecmp(pk->name, lbl_80352710) == 0) {
        F(S32, o, 0x77c) = 0xf;
    } else if (strcasecmp(pk->name, lbl_80353070) == 0) {
        F(S32, o, 0x77c) = 0xd;
    } else if (strcasecmp(pk->name, lbl_80355AFC) == 0) {
        F(S32, o, 0x77c) = 8;
    } else if (strcasecmp(pk->name, lbl_80355B08) == 0) {
        F(S32, o, 0x77c) = 0xd;
    } else if (strcasecmp(pk->name, lbl_80353B38) == 0) {
        F(S32, o, 0x77c) = 1;
    } else if (strcasecmp(pk->name, lbl_803526D4) == 0) {
        F(S32, o, 0x77c) = 0xd;
    } else if (strcasecmp(pk->name, lbl_80352D18) == 0) {
        F(S32, o, 0x77c) = 0xd;
    } else if (strcasecmp(pk->name, lbl_80355B10) == 0) {
        F(S32, o, 0x77c) = 0xd;
    } else if (strncasecmp(pk->name, lbl_80355B20, 0xb) == 0) {
        F(S32, o, 0x77c) = 8;
        fn_800939A8(o, 8);
        fn_800939CC(o, 8);
        F(S32, o, 0x784) = 1;
    } else if (strcasecmp(pk->name, lbl_80355B2C) == 0) {
        F(S32, o, 0x77c) = 5;
        fn_800939A8(o, 0x3b);
        fn_800939CC(o, 0x3b);
        F(S32, o, 0x784) = 0;
    } else if (strncasecmp(pk->name, lbl_80355B38, 7) == 0) {
        F(S32, o, 0x784) = 0;
        F(S32, o, 0x77c) = 8;
    } else if (strncasecmp(pk->name, lbl_80355B40, 0xe) == 0) {
        F(S32, o, 0x77c) = 0x1a;
    } else if (strncasecmp(pk->name, lbl_80355B50, 0xa) == 0) {
        F(S32, o, 0x77c) = 0x1b;
    }
    if (strcasecmp(pk->name, lbl_80351D98) == 0)
        F(S32, o, 0x77c) = 1;
    F(S32, o, 0x7ac) = 0;
    CActor_GetBoneMatrix(o, lbl_80350028, (unsigned char*)(o + 0x7bc));
    return 1;
}
