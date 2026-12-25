#include "port/types.h"
#include "game/vtab.h"
struct P { char pad[0xc]; S32 f0c; char pad2[0xa0 - 0x10]; S32 pa0; char pad3[0x174 - 0xa4]; S32 p174; };
struct OB { char pad[0x30]; VS8(a) VS8(b) VS2(c) virtual void Init(); };
struct O : OB {
    char pad2[0x80 - 0x34];
    GP(char) p80;
    char pad3[0xa0 - 0x84];
    S32 pa0;
    char pad4[0xb0 - 0xa4];
    S32 ib0;
    F32 fb4;
    char pad5[0x10c - 0xb8];
    S32 i10c, pad6;
    F32 f114;
    S32 i118;
};
static inline int& IAt(char* b, int off) { return *(S32*)(b + off); }
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_803803C0[];
extern F32 lbl_803803C4[];
int fn_8023ABD0(O*, int);
int AnimMixer__Create(int, int);
int BoneChainSet__CreateFromModel(char*);
void fn_802B01AC(char*, float);
void fn_8023C32C(O*);
}
extern "C" int fn_8023AAC0(O* o, int pa4) {
    if (!fn_8023ABD0(o, pa4)) return 0;
    int v = F(int, o->p80, 0xc);
    if (v) F(int, o->p80, 0x174) = AnimMixer__Create(7, v);
    else F(int, o->p80, 0x174) = v;
    o->pa0 = BoneChainSet__CreateFromModel(o->p80);
    o->Init();
    for (int i = 0; i < 4; i++) fn_802B01AC(o->p80 + (i * 0x14 + 0x108), lbl_803803C0[0]);
    for (int i = 0; i < 4; i++) IAt(o->p80 + 0xf0, i * 4) = 0;
    float k = lbl_803803C4[0];
    int z = 0;
    o->ib0 = z;
    o->fb4 = k;
    fn_8023C32C(o);
    o->f114 = k;
    o->i10c = z;
    o->i118 = F(int, o->p80, 0xa0);
    return 1;
}
