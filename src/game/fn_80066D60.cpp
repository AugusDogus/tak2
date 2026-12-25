#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#include "game/widget.h"
// Game clock (+0x0c milliseconds, +0x1c frame time, +0x3c speed mode).
struct Clock { char pad[0xc]; U32 ms; char pad2[0xc]; F32 frame; char pad3[0x1c]; S32 mode; };
struct Seg { Vec3f a, b; Seg(const Vec3f& p, const Vec3f& q) : a(p), b(q) {} };
struct HitRec { Vec3f pos, normal; S32 surface, extra; };
struct CamCtl;
struct Cam { char pad[0x40]; Vec3f pos; char pad4c[0x34]; GP(CamCtl) ctl; char pad84[0xe0 - 0x84]; };
struct Save { char pad[0xe4]; F32 idle; S32 attract; char padec[0x10]; S32 movie; char pad100[0x516c - 0x100]; char hud[0x54a0 - 0x516c]; S32 heapA; };
struct Level { char pad[4]; S32 id; char pad8[8]; U32 players; char pad14[4]; U32 cams; char pad1c[4]; S32 kind; };
struct Eff38 { char d[0x14]; F32 t; char e[0x38 - 0x18]; };
struct Eff260 { char d[0x260]; };
struct MainHud : Widget { char e[0x6cf14 - 0x19c]; S32 ready; };
struct World {
    char pad0[0x28]; S32 paused; GP(char) f2c; char pad30[4]; S32 f34; char pad38[8]; S32 f40;
    char pad44[0x394 - 0x44]; S32 f394; S32 f398; char pad39c[4]; GP(Level) level; S32 f3a4;
    char pad3a8[0x40c - 0x3a8]; U32 frame; char pad410[0x1ad4 - 0x410]; S32 under[2]; char pad1adc[0x1bac - 0x1adc];
    char f1bac[0x44]; char f1bf0[0x18]; F32 wobble[2]; char pad1c10[0x26a8 - 0x1c10];
    Eff38 eff[2]; char pad2718[0x2d18 - 0x2718]; Eff260 e260[2]; char pad31d8[0x3870 - 0x31d8]; S32 f3870;
    char pad3874[0x388c - 0x3874]; GP(MainHud) hud; char pad3890[0x38bc - 0x3890]; S32 f38bc; char pad38c0[0x38f4 - 0x38c0];
    GP(char) f38f4; GP(char) f38f8; char pad38fc[0x3910 - 0x38fc]; U32 endFrame;
};
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int Held(int); virtual void w7(); virtual void w8(); virtual void w9(); virtual void Clear(int); };
struct CamCtl { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Mode(); };
struct Music { char pad[0x7c]; S32 f7c; };
extern "C" {
extern Clock lbl_803D525C;
extern F32 lbl_803D5278[];               // real frame time
extern F32 lbl_8040506C;
extern F32 lbl_80404F6C;
extern GP(World) lbl_80404F64;
extern GP(Save) lbl_80404EDC;               // save data
extern GP(char) lbl_80405778;
extern GP(Cam) lbl_8040572C;               // player cameras (0xe0 each)
extern GP(Pads) lbl_804055C4;
extern GP(Music) lbl_80405788;               // music
extern GP(char) lbl_80405948;
extern GP(char) lbl_8040594C;
extern GP(char) lbl_80405950;
extern GP(char) lbl_80405954;
extern GP(char) lbl_804060DC;
extern char lbl_803E0370[];
extern char lbl_803D617C[];              // light list
extern GP(char) lbl_80399EDC[];             // level music names
extern GP(char) lbl_8039AA7C[];             // attract-mode movies
extern F32 lbl_803A9380[];
void fn_80299610(int, int, int);
void fn_801BCAAC(void);
void fn_801BCD70(int);                   // profiler begin
void fn_801BCE44(int);                   // profiler end
void fn_8006AAA8(void*);
void fn_80054084(void);
int fn_8006B484(void*);
void fn_8006B2F0(void*);
void fn_800EDE28(void);
void fn_80067760(void*, float);
void fn_8006D948(void*);
void fn_80088718(char*);
void fn_800554DC(void*, float);
void fn_80058188(void*, float);
void fn_802C6948(float);
void fn_8006E140(void*, float);
void fn_8009FE00(void);
void fn_801BC2BC(int, float, float);
void fn_80254DB4(char*);
void fn_8003BDDC(int);
void fn_800995DC(char*);
void fn_8029992C(int, int);
int fn_8029989C(int);
void fn_800680E4(void*, int, int);
int fn_801AB198(void);
void fn_80260484(void*);
char* fn_802383FC(void*);                // movie player ctor
void fn_8023857C(char*, char*, int);
void fn_802384E8(char*, void (*)(void));
int fn_802387BC(char*, S32*);
void fn_802388AC(char*);
void fn_80238424(char*, int);
void fn_8004F378(void);
int fn_80190E70(char*);                  // strlen
void fn_8025DC20(void*, char*, int, float, float);
void fn_80214814(void*);
int fn_80053F68(int);
int fn_802DD678(char*, Seg*, HitRec*, int);   // in a2=6f
float fn_8018D424(float);                // sinf
void fn_802B3F2C(float);
int fn_80054618(int, int, int);
void fn_800F6478(void*);
void fn_802F55DC(float, float, float, float);
void fn_802F591C(void*, void*);
void fn_802E8100(void*, void*);
void fn_802EC13C(void*, void*);
void fn_802F3B00(char*);
void fn_802DD3E4(void*, void*);
void fn_802FC0DC(void*, void*);
void fn_802EE810(char*, void*, int);
void fn_80066C10(void*);
void fn_80066D00(void*);
void fn_80082F7C(char*);
void fn_80272438(void);
void fn_8006B48C(void*);
char* fn_8026C034(void);
void fn_8026C868(char*);
void fn_802D2420(void);
void fn_80299188(void);
void fn_80278B1C(char*);
void fn_80068360(void*);
}

// Move the flash value toward 0 by d.
static inline void StepFlash(float d)
{
    if (lbl_8040506C > 0.0f) {
        lbl_8040506C -= d;
        if (lbl_8040506C < 0.0f) lbl_8040506C = 0.0f;
    } else if (lbl_8040506C < 0.0f) {
        lbl_8040506C += d;
        if (lbl_8040506C > 0.0f) lbl_8040506C = 0.0f;
    }
}

// World update, once per frame: advance the frame counter (stop scripted music when the end
// frame is reached), game speed, a value decaying toward 0, input/players/entities/HUD, time
// based subsystems, the attract-mode movie after 30s idle on the title level, then (unless
// paused) per-player cameras and the underwater check with its wobble, rendering passes, level
// specials and the HUD. Returns 0 while paused (+0x28) (owns its literals).
extern "C" int fn_80066D60(World* o)
{
    float dt = lbl_803D525C.frame;
    if (++o->frame >= o->endFrame) {
        fn_80299610(0, 0, 0);
        o->endFrame = 0x7fffffff;
    }
    if (o->f38bc) fn_801BCAAC();
    fn_801BCD70(0x22);
    fn_8006AAA8(o);
    StepFlash(lbl_803D525C.frame);
    fn_80054084();
    if (!fn_8006B484(o)) fn_8006B2F0(o);
    fn_800EDE28();
    if (o->f40) fn_80067760(o, 0.1f);
    else fn_80067760(o, dt);
    fn_8006D948(o);
    fn_80088718(o->f38f8);
    fn_800554DC(lbl_80404EDC->hud, lbl_803D525C.frame);
    fn_80058188(o->f1bf0, lbl_803D525C.frame);
    fn_802C6948((float)lbl_803D525C.ms * 0.001f);
    fn_8006E140(o, lbl_803D525C.frame);
    fn_8009FE00();
    fn_801BC2BC(lbl_803D525C.mode == 0, (float)lbl_803D525C.ms * 0.001f, lbl_803D525C.frame);
    if (lbl_80404F64->f394) fn_80254DB4(lbl_80405778);
    fn_8003BDDC(lbl_80404EDC->heapA);
    if (o->f38f4 && !o->f34) fn_800995DC(o->f38f4);
    if (o->f40) {
        fn_8029992C(0, 0);
        if (!fn_8029989C(0)) {
            o->f40 = 0;
            fn_800680E4(o, -1, -1);
        }
    }
    if (o->level->kind == 1) {
        int input = 0;
        if (lbl_804055C4->Held(0)) {
            lbl_804055C4->Clear(0);
            input = fn_801AB198();
        }
        float ft = lbl_803D5278[0];
        if (!input && !lbl_80404EDC->attract) lbl_80404EDC->idle += ft;
        else lbl_80404EDC->idle = 0.0f;
        if (lbl_80404EDC->idle > 30.0f) {
            lbl_80404EDC->attract = 1;
            fn_80260484(lbl_80405788);
            char* m = fn_802383FC(::operator new(0x14));
            S32 done = 0;
            fn_8023857C(m, lbl_8039AA7C[lbl_80404EDC->movie], 1);
            if (++lbl_80404EDC->movie > 3) lbl_80404EDC->movie = 0;
            fn_802384E8(m, fn_8004F378);
            while (!done && fn_802387BC(m, &done)) {}
            fn_802388AC(m);
            if (m) fn_80238424(m, 3);
            lbl_80404EDC->attract = 0;
            char* song = lbl_80399EDC[0];
            if (fn_80190E70(song)) fn_8025DC20(lbl_80405788, song, 1, 4.0f, 0.0f);
            lbl_80405788->f7c = 0;
            lbl_80404EDC->idle = 0.0f;
            o->level->kind = 1;
        }
    }
    if (!o->paused) {
        if (lbl_80404F64->f398) {
            for (unsigned i = 0; i < o->level->cams; i++) {
                fn_80214814(&lbl_8040572C[i]);
                if (o->level->players > o->level->cams) fn_80214814(&lbl_8040572C[1]);
                o->eff[i].t += dt * 0.4f;
                int pl = fn_80053F68(i);
                HitRec hit;
                Vec3f top = lbl_8040572C[i].pos;
                Vec3f bottom = top;
                top.y += 1000.0f;
                Seg s(bottom, top);
                if (fn_802DD678(lbl_80405948, &s, &hit, 0)) {
                    o->f3870 = 1;
                    o->under[i] = 1;
                } else {
                    o->f3870 = 0;
                    o->under[i] = 0;
                }
                if (o->f3870) {
                    Clock* c = &lbl_803D525C;
                    float t = lbl_80404F6C + c->frame * 1.5f;
                    lbl_80404F6C = t;
                    float amp = 2.1f;
                    float t2 = t * 0.33f;
                    float w1 = fn_8018D424(t);
                    float w2 = fn_8018D424(t2);
                    fn_802B3F2C(w2 * amp + (w1 * amp + o->wobble[i]));
                }
                CamCtl* ctl = lbl_8040572C[i].ctl;
                int mode;
                if (!ctl) mode = 0; else mode = ctl->Mode();
                if (mode == 10 && fn_80054618(pl, 0x12, 0)) fn_800F6478(&o->e260[i]);
            }
        }
        Cam* cams = lbl_8040572C;
        fn_802F55DC(lbl_803A9380[6], 1.3333334f, lbl_803A9380[4], lbl_803A9380[5]);
        fn_802F591C(o->f1bac, cams);
        fn_802E8100(lbl_8040594C, cams);
        fn_802EC13C(lbl_80405950, cams);
        fn_802F3B00(lbl_803E0370);
        if (lbl_80405948) fn_802DD3E4(lbl_80405948, cams);
        if (lbl_804060DC) fn_802FC0DC(lbl_804060DC, cams);
        fn_802EE810(lbl_80405954, cams, 0);
        o->hud->Refresh();
        fn_80066C10(o);
        if (o->level->id == 0x2a) fn_80066D00(o);
        if (o->f40) {
            fn_8029992C(0, 0);
            o->f3a4 = 0;
        }
        if (o->f2c) fn_80082F7C(o->f2c);
        fn_801BCD70(0x23);
        fn_80272438();
        fn_801BCE44(0x23);
        fn_8006B48C(o);
        if (fn_8026C034()) fn_8026C868(fn_8026C034());
        fn_802D2420();
        fn_801BCD70(0x24);
        fn_80299188();
        fn_801BCE44(0x24);
        fn_801BCE44(0x22);
        if (o->hud->ready) o->hud->s120();
    }
    if (o->paused) return 0;
    fn_80278B1C(lbl_803D617C);
    if (o->f3a4 && !o->f40) {
        fn_80068360(o);
        o->f3a4 = 0;
    }
    return 1;
}
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600020=1,0x80404EDC=0x92300000,0x923000e8=0,0x923000e4=0x42200000,0x923000fc=3 PPC_VRET=0 PPC_AFTER=fn_802387BC:a2+0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600020=1,0x92600004=0x2a,0x80404EDC=0x92300000,0x923000e8=0,0x923000e4=0x42200000,0x923000fc=1 PPC_VRET=0 PPC_RET=fn_802387BC=0
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600018=2,0x92600010=3,0x92600004=0x2a,a1+0x28=0,0x80404F64=0x92400000,0x92400398=1 PPC_VRET=10 PPC_RET=fn_80054618=1 PPC_SEEDSTUB=1
