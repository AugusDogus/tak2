// ppcdiff-run: PPC_RET=fn_80202138=0
// ppcdiff-run: PPC_RET=fn_80202138=1 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000,fn_80190C20=0 PPC_POKE=a1+0x264=1,0x92100000=0x41000000,0x803A1338=0x92200000,0x803A133C=4,0x803A1340=0x92200010,0x803A1344=7,0x803A1348=0,0x803A134C=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000,fn_80190C20=1 PPC_POKE=a1+0x264=1,0x92100000=0x41000000,0x803A1338=0x92200000,0x803A133C=4,0x803A1340=0x92200010,0x803A1344=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000 PPC_RETSEQ=fn_80190C20=1/0/1/0 PPC_POKE=a1+0x264=1,0x92100000=0x41000000,0x803A1338=0x92200000,0x803A133C=4,0x803A1340=0x92200010,0x803A1344=7,0x803A1348=0,0x803A134C=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000 PPC_POKE=a1+0x264=1,0x92100000=0,0x803A133C=0
// ppcdiff-run: PPC_RET=fn_80202138=1 PPC_POKE=a1+0x264=0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
struct KindName { GP(char) name; S32 kind; };
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern char lbl_8035B298[], lbl_8035B2A8[], lbl_8035B2B4[], lbl_8035B2C4[], lbl_8035B2D0[], lbl_8035B2D8[], lbl_8035B2E0[];
extern KindName lbl_803A1338[];          // name -> kind table, ends at kind 0
extern char lbl_803D5340[];              // message hub
int fn_800AC850(char*);
int fn_80190C20(const char*, const char*);      // strcmp
void fn_801CA53C(char*, char*, int);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);
char* fn_801E1E58(void*, const char*, const char*);   // setting string (name, default)
int fn_80202138(char*);
void fn_80252418(char*);
void* fn_80293088(const char* name, Vec3f*, int, int, int, int, int, int, int);   // looping effect
}
struct Shape { VS8(a) VS6(b) virtual char* Info(); };
struct Obj { char pad[0x30]; VS8(a) VS3(b) virtual void S11(int); };
// Trigger object setup from its level settings (returns 0 when the base setup fails). A configured trigger (p+0x264)
// reads two optional effect names (one started at the origin offset p+0x42c, one at the object's position copied to
// p+0x438), a mode word (p+0x410: 0, 3 or -1) and a kind looked up in lbl_803A1338 (p+0x414), then fn_800AC850. The
// squared smaller of two shape extents goes to p+0x44c and the object registers with the message hub.
extern "C" int fn_800AC1AC(char* p)
{
    if (fn_80202138(p) == 0)
        return 0;
    F(S32, p, 0x428) = 0;
    F(S32, p, 0x448) = 0;
    F(S32, p, 0x424) = 0;
    F(S32, p, 0x420) = 0;
    F(F32, p, 0x444) = 0.0f;
    if (F(S32, p, 0x264) != 0) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8035B298);
        char* s = fn_801E1E58(lbl_803D55F4, lbl_8035B2A8, lbl_8035B2A8);
        if (s != 0 && s[0] != 0) {
            F(F32, p, 0x42c) = 0.0f;
            F(F32, p, 0x434) = 0.0f;
            F(F32, p, 0x430) = 0.0f;
            F(GP(void), p, 0x424) = fn_80293088(s, (Vec3f*)(p + 0x42c), 0, 0, 0, 0, 0, 0, -1);
        }
        s = fn_801E1E58(lbl_803D55F4, lbl_8035B2B4, lbl_8035B2B4);
        if (s != 0 && s[0] != 0) {
            F(U32, p, 0x438) = F(U32, p, 0x34);
            F(U32, p, 0x440) = F(U32, p, 0x3c);
            F(U32, p, 0x43c) = F(U32, p, 0x38);
            F(GP(void), p, 0x420) = fn_80293088(s, (Vec3f*)(p + 0x438), 0, 0, 0, 0, 0, 0, -1);
        }
        s = fn_801E1E58(lbl_803D55F4, lbl_8035B2C4, lbl_8035B2C4);
        F(S32, p, 0x410) = -1;
        if (s != 0) {
            if (fn_80190C20(s, lbl_8035B2D0) == 0)
                F(S32, p, 0x410) = 0;
            else if (fn_80190C20(s, lbl_8035B2D8) == 0)
                F(S32, p, 0x410) = 3;
        }
        s = fn_801E1E58(lbl_803D55F4, lbl_8035B2E0, lbl_8035B2E0);
        F(S32, p, 0x414) = -1;
        if (s != 0) {
            for (KindName* e = lbl_803A1338; e->kind != 0; e++) {
                if (fn_80190C20(s, (char*)e->name) == 0)
                    F(S32, p, 0x414) = e->kind;
            }
            fn_800AC850(p);
        }
    }
    F(S32, p, 0x41c) = 1;
    F(S32, p, 0x418) = 0;
    float a = F(F32, ((Shape*)(p + 0x190))->Info(), 0x10);
    float b = F(F32, ((Shape*)(p + 0x190))->Info(), 0x18);
    float m = b;
    if (!OGe(a, b))
        m = a;
    F(F32, p, 0x44c) = m * m;
    fn_80252418(p);
    ((Obj*)p)->S11(1);
    F(S32, p, 0x3f0) = 5;
    fn_801CA53C(lbl_803D5340, p + 0x194, 0x20000);
    F(S32, p, 0x480) = -1;
    return 1;
}
