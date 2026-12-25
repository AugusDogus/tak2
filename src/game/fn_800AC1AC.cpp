// ppcdiff-run: PPC_RET=fn_80202138=0
// ppcdiff-run: PPC_RET=fn_80202138=1 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000,fn_80190C20=0 PPC_POKE=a1+0x264=1,0x92100000=0x41000000,0x803A1338=0x92200000,0x803A133C=4,0x803A1340=0x92200010,0x803A1344=7,0x803A1348=0,0x803A134C=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000,fn_80190C20=1 PPC_POKE=a1+0x264=1,0x92100000=0x41000000,0x803A1338=0x92200000,0x803A133C=4,0x803A1340=0x92200010,0x803A1344=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000 PPC_RETSEQ=fn_80190C20=1/0/1/0 PPC_POKE=a1+0x264=1,0x92100000=0x41000000,0x803A1338=0x92200000,0x803A133C=4,0x803A1340=0x92200010,0x803A1344=7,0x803A1348=0,0x803A134C=0
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_801E1E58=0x92100000 PPC_POKE=a1+0x264=1,0x92100000=0,0x803A133C=0
// ppcdiff-run: PPC_RET=fn_80202138=1 PPC_POKE=a1+0x264=0 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Pad;
struct KindName { GP(char) name; S32 kind; };
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern KindName lbl_803A1338[];          // name -> kind table, ends at kind 0
extern char lbl_803D5340[];              // message hub
void fn_800AC850(Pad*);
int fn_80190C20(const char*, const char*);      // strcmp
void fn_801CA53C(char*, void*, int);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);
char* fn_801E1E58(void*, const char*, const char*);   // setting string (name, default)
int fn_80202138(Pad*);
void fn_80252418(Pad*);
void* fn_80293088(const char* name, Vec3f*, void*, int, int, int, int, int, int);   // looping effect
}
struct Bounds { char p0[0x10]; F32 x, y, z; };
struct Shape { VS8(a) VS6(b) virtual Bounds* Info(); };
struct Body : Shape { char handle[4]; };
struct PadBase { char p0[0x30]; VS8(a) VS3(b) virtual void Hide(int); };
struct Pad : PadBase {
    Vec3f pos;
    char p40[0x190 - 0x40];
    Body body;
    char p198[0x264 - 0x198];
    S32 configured;
    char p268[0x3f0 - 0x268];
    S32 f3f0;
    char p3f4[0x410 - 0x3f4];
    S32 mode, kind, f418, f41c;
    GP(void) trigFx;
    GP(void) topFx;
    S32 f428;
    Vec3f top, trig;
    F32 f444;
    S32 f448;
    F32 radiusSq;
    char p450[0x480 - 0x450];
    S32 player;
};
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
// Pressure pad setup from its level settings (returns 0 when the base setup fails). A configured pad reads two
// optional effect names (one started at the origin, one at the object's position), a mode word (0, 3 or -1) and
// a kind looked up in lbl_803A1338, then fn_800AC850. The squared smaller of two shape extents is kept and the
// object registers with the message hub.
extern "C" int fn_800AC1AC(Pad* p)
{
    char* kind = 0;
    if (!fn_80202138(p))
        return 0;
    p->f448 = 0;
    p->topFx = 0;
    p->trigFx = 0;
    p->f444 = 0.0f;
    p->f428 = 0;
    if (p->configured) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, "voltrigger_info");
        char* s = fn_801E1E58(lbl_803D55F4, "topemitter", "topemitter");
        if (s && s[0]) {
            p->top.Set(0.0f, 0.0f, 0.0f);
            p->topFx = fn_80293088(s, &p->top, 0, 0, 0, 0, 0, 0, -1);
        }
        s = fn_801E1E58(lbl_803D55F4, "bottomemitter", "bottomemitter");
        if (s && s[0]) {
            p->trig = p->pos;
            p->trigFx = fn_80293088(s, &p->trig, 0, 0, 0, 0, 0, 0, -1);
        }
        char* mode = fn_801E1E58(lbl_803D55F4, "triggertype", "triggertype");
        p->mode = -1;
        if (mode) {
            if (!fn_80190C20(mode, "AABB"))
                p->mode = 0;
            else if (!fn_80190C20(mode, "Path"))
                p->mode = 3;
        }
        kind = fn_801E1E58(lbl_803D55F4, "triggeraction", "triggeraction");
        p->kind = -1;
        if (kind) {
            for (int i = 0; lbl_803A1338[i].kind; i++) {
                if (!fn_80190C20(kind, lbl_803A1338[i].name))
                    p->kind = lbl_803A1338[i].kind;
            }
            fn_800AC850(p);
        }
    }
    p->f418 = 0;
    p->f41c = 1;
    float x = ((Shape*)&p->body)->Info()->x;
    float r = Min(x, ((Shape*)&p->body)->Info()->z);
    p->radiusSq = r * r;
    fn_80252418(p);
    p->Hide(1);
    p->f3f0 = 5;
    fn_801CA53C(lbl_803D5340, p->body.handle, 0x20000);
    p->player = -1;
    return 1;
}
