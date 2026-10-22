#include "port/types.h"
// ppcdiff-plain: off the class ids are set by the runs
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0,0x92100000=0x20,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x10,0x9210008c=1,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x11,0x9210008c=1,0x92100090=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0,0x92100000=0x111,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0,0x92100000=0x12,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x13,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x211,0x9210008c=0,0x92100090=0
// ppcdiff: vfill=1 vstk=1
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern U32 lbl_80405C00;                 // flag mask
extern S32 lbl_803C5C8C[], lbl_803C5D1C[], lbl_803C5D4C[], lbl_803C5D8C[];   // class ids / masks
extern char lbl_803D5340[];              // message hub
extern char lbl_803618D0[];              // input name
extern char lbl_803618DC[], lbl_803618F4[];     // debug formats
void fn_801150F4(char*, const char*, int, int);
int fn_8018E650(char*, const char*, ...);   // out a1=4   sprintf
void fn_801CA6EC(void*, int, void*, void*, void*);  // send a message
}
struct Probe { char pad[4]; virtual void Set(GP(char)* v); };
static inline bool Is(char* o, S32* cls) { return (F(S32, o, 0) & cls[1]) == cls[0]; }
// A player ability block (s; *s = player) touches object o: unless o's flags (+0x10) have the masked bit, the
// "use" prompt is shown. A live object of class lbl_803C5C8C is sent message 0x20014 through its listener (+0x194
// for creatures, +0x348 for vehicles) and, for vehicles and for creatures of class lbl_803C5D4C, handed to the
// player's +0x3d8 probe; debug texts with the object's name are formatted into local buffers.
extern "C" void fn_80137EC0(char* s, char* o)
{
    char bufA[0x10];
    char bufB[0x100];
    if ((F(U32, o, 0x10) & lbl_80405C00) == 0) fn_801150F4(F(GP(char), s, 0), lbl_803618D0, 1, 0);
    if (!Is(o, lbl_803C5C8C)) return;
    if (F(S32, o, 0x8c) != 0 && F(S32, o, 0x90) <= 0) {
        fn_8018E650(bufB, lbl_803618DC, F(GP(char), F(GP(char), o, 0x80), 0x94) + 0x20);
        return;
    }
    if (Is(o, lbl_803C5D1C)) {
        fn_801CA6EC(lbl_803D5340, 0x20014, F(GP(void), s, 0), s, o != 0 ? o + 0x194 : (char*)0);
        if (Is(o, lbl_803C5D4C)) {
            PORT_TEMP0(GP(char), tmp);
            tmp = o;
            F(GP(Probe), F(GP(char), s, 0), 0x3d8)->Set(&tmp);
        }
    } else if (Is(o, lbl_803C5D8C)) {
        fn_801CA6EC(lbl_803D5340, 0x20014, F(GP(void), s, 0), s, o != 0 ? o + 0x348 : (char*)0);
        PORT_TEMP0(GP(char), tmp);
        tmp = o;
        F(GP(Probe), F(GP(char), s, 0), 0x3d8)->Set(&tmp);
    }
    fn_8018E650(bufA, lbl_803618F4, F(GP(char), F(GP(char), o, 0x80), 0x94) + 0x20);
}
