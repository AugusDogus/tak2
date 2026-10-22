// ppcdiff-plain: off the piece list at p+0x7ac must end; random memory makes it endless
// ppcdiff-run: PPC_POKE=a1+0x7ac=0,a1+0x5fc=0 PPC_RET=fn_80190D44=1
// ppcdiff-run: PPC_POKE=a1+0x7ac=0,a1+0x5fc=0x4100 PPC_RET=fn_80190D44=0,fn_80190C20=1
// ppcdiff-run: PPC_POKE=a1+0x7ac=0x92100000,0x92100014=0x92100100,0x92100114=0,a1+0x5fc=0x4100 PPC_RET=fn_80190D44=0 PPC_RETSEQ=fn_80190C20=1/1/0
// ppcdiff-run: PPC_POKE=a1+0x7ac=0x92100000,0x92100014=0,a1+0x5fc=0 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803A0280[];              // prop kind table (0x68-byte entries: name, +0x32 sound name, +0x64 volume)
extern char lbl_8034BB90[];              // ""
extern GP(char) const lbl_80405778;               // object manager
extern char lbl_803D5340[];              // message hub
void fn_800922E4(void*, float);
char* fn_800A08A0(char*, S32*, Vec3f*, F32*, Vec3f*, Vec3f*, U32, U32, float, float);   // in a2=2 a3=3 a4=9 a5=3 a6=3
int fn_80190C20(const char*, const char*);      // strcmp
int fn_80190D44(const char*, const char*);
void* fn_801BB8D8(int);                  // new
int fn_801C0A78(const char*, Vec3f*, int, int);        // in a2=3   (sound by name at a position)
void fn_801C0BD0(char*, char*, char*, float, float);
void fn_801CA6EC(void*, int, void*, void*, void*);     // post a message
void fn_8020B34C(char*);
void fn_80253E94(char*, char*);
void fn_802760C4(char*, S32*);           // out a2=2
void fn_8028D774(const char*, Vec3f*, Vec3f*, int, int, int, float, float, float, float, int, int, int, int);   // in a2=3 a3=3
}
// Breaks a prop (p) apart: every piece on its list (p+0x7ac: {model, object out, offset vec, .., next at +0x14}) has
// its offset turned by the prop's matrix and becomes a debris object there (fn_800A08A0, registered with the object
// manager); the break effect (name at p+0x5fe) plays one unit above the prop, the break sound is either the prop's
// own (p+0x662) or the one of its kind in lbl_803A0280; then the prop is retired and message 0x2005c is posted.
extern "C" void fn_8008D518(char* p)
{
    PORT_TEMP(Vec3f, zero)(0.0f, 0.0f, 0.0f);
    for (char* n = F(GP(char), p, 0x7ac); n != 0; n = F(GP(char), n, 0x14)) {
        const F32* M = &F(F32, p, 0x40);
        float ox = F(F32, n, 8), oy = F(F32, n, 0xc), oz = F(F32, n, 0x10);
        float x = oz * M[6] + (ox * M[0] + oy * M[3]);
        float y = oz * M[7] + (ox * M[1] + oy * M[4]);
        float z = oz * M[8] + (ox * M[2] + oy * M[5]);
        F(F32, n, 8) = x;
        F(F32, n, 0x10) = z;
        F(F32, n, 0xc) = y;
        PORT_TEMP0(S32, desc[2]);
        fn_802760C4(F(GP(char), n, 0), desc);
        char* mem = (char*)fn_801BB8D8(0x37c);
        PORT_TEMP(Vec3f, at)(F(F32, p, 0x34) + F(F32, n, 8), F(F32, p, 0x38) + F(F32, n, 0xc), F(F32, p, 0x3c) + F(F32, n, 0x10));
        char* obj = fn_800A08A0(mem, desc, &at, &F(F32, p, 0x40), &zero, &zero, F(U32, p, 0x760), F(U32, p, 0x764), F(F32, p, 0x794), 2.0f);
        F(GP(char), n, 4) = obj;
        fn_80253E94(lbl_80405778, obj);
    }
    if (F(U8, p, 0x5fe) != 0) {
        PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
        PORT_TEMP(Vec3f, at)(F(F32, p, 0x34), F(F32, p, 0x38) + 1.0f, F(F32, p, 0x3c));
        fn_8028D774(p + 0x5fe, &at, &up, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    if (fn_80190D44(p + 0x662, lbl_8034BB90) == 0) {
        for (unsigned i = 0; i <= 6; i++) {
            char* e = lbl_803A0280 + i * 0x68;
            if (fn_80190C20(e, p + 0x5cc) == 0) {
                fn_801C0BD0(e + 0x32, p, 0, F(F32, e, 0x64), 0.0f);
                break;
            }
        }
    } else {
        fn_801C0A78(p + 0x662, (Vec3f*)(p + 0x34), 0, 0);
    }
    fn_800922E4(p, 0.0f);
    F(S32, p, 0x75c) = 0;
    F(S32, p, 0x7b0) = 0;
    fn_8020B34C(p);
    fn_801CA6EC(lbl_803D5340, 0x2005c, p, p, p + 0x194);
}
