#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#include "game/widget.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Game clock (+0x0c milliseconds, +0x1c frame time, +0x3c speed mode).
struct Clock { char pad[0xc]; U32 ms; char pad2[0xc]; F32 frame; char pad3[0x1c]; S32 mode; };
struct Seg { Vec3f a, b; };
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int Held(int); virtual void w7(); virtual void w8(); virtual void w9(); virtual void Clear(int); };
struct CamCtl { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Mode(); };
extern "C" {
extern Clock lbl_803D525C;
extern F32 lbl_803D5278;               // real frame time
extern F32 lbl_8040506C;
extern F32 lbl_80404F6C;
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;               // save data
extern GP(char) lbl_80405778;
extern GP(char) lbl_8040572C;               // player cameras (0xe0 each)
extern GP(Pads) lbl_804055C4;
extern char* const lbl_80405788;               // music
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
void fn_8006AAA8(char*);
void fn_80054084(void);
int fn_8006B484(char*);
void fn_8006B2F0(char*);
void fn_800EDE28(void);
void fn_80067760(char*, float);
void fn_8006D948(char*);
void fn_80088718(char*);
void fn_800554DC(char*, float);
void fn_80058188(char*, float);
void fn_802C6948(float);
void fn_8006E140(char*, float);
void fn_8009FE00(void);
void fn_801BC2BC(int, float, float);
void fn_80254DB4(char*);
void fn_8003BDDC(int);
void fn_800995DC(char*);
void fn_8029992C(int, int);
int fn_8029989C(int);
void fn_800680E4(char*, int, int);
int fn_801AB198(void);
void fn_80260484(char*);
char* fn_802383FC(void*);                // movie player ctor
void fn_8023857C(char*, char*, int);
void fn_802384E8(char*, void (*)(void));
int fn_802387BC(char*, S32*);
void fn_802388AC(char*);
void fn_80238424(char*, int);
void fn_8004F378(void);
int fn_80190E70(char*);                  // strlen
void fn_8025DC20(char*, char*, int, float, float);
void fn_80214814(char*);
int fn_80053F68(int);
int fn_802DD678(char*, Seg*, Vec3f*, int);   // in a2=6f
float fn_8018D424(float);                // sinf
void fn_802B3F2C(float);
int fn_80054618(int, int, int);
void fn_800F6478(char*);
void fn_802F55DC(float, float, float, float);
void fn_802F591C(char*, char*);
void fn_802E8100(char*, char*);
void fn_802EC13C(char*, char*);
void fn_802F3B00(char*);
void fn_802DD3E4(char*, char*);
void fn_802FC0DC(char*, char*);
void fn_802EE810(char*, char*, int);
void fn_80066C10(char*);
void fn_80066D00(char*);
void fn_80082F7C(char*);
void fn_80272438(void);
void fn_8006B48C(char*);
char* fn_8026C034(void);
void fn_8026C868(char*);
void fn_802D2420(void);
void fn_80299188(void);
void fn_80278B1C(char*);
void fn_80068360(char*);
}

// World update, once per frame: advance the frame counter (stop scripted music when the end
// frame is reached), game speed, a value decaying toward 0, input/players/entities/HUD, time
// based subsystems, the attract-mode movie after 30s idle on the title level, then (unless
// paused) per-player cameras and the underwater check with its wobble, rendering passes, level
// specials and the HUD. Returns 0 while paused (+0x28) (owns its literals).
extern "C" int fn_80066D60(char* o)
{
    Clock* c = &lbl_803D525C;
    float dt = c->frame;
    if (++F(unsigned, o, 0x40c) >= F(unsigned, o, 0x3910)) {
        fn_80299610(0, 0, 0);
        F(int, o, 0x3910) = 0x7fffffff;
    }
    if (F(int, o, 0x38bc)) fn_801BCAAC();
    fn_801BCD70(0x22);
    fn_8006AAA8(o);
    float v = lbl_8040506C;
    if (v > 0.0f) {
        v -= c->frame;
        lbl_8040506C = v;
        if (v < 0.0f) lbl_8040506C = 0.0f;
    } else if (v < 0.0f) {
        v += c->frame;
        lbl_8040506C = v;
        if (v > 0.0f) lbl_8040506C = 0.0f;
    }
    fn_80054084();
    if (!fn_8006B484(o)) fn_8006B2F0(o);
    fn_800EDE28();
    if (F(int, o, 0x40)) fn_80067760(o, 0.1f);
    else fn_80067760(o, dt);
    fn_8006D948(o);
    fn_80088718(F(char*, o, 0x38f8));
    c = &lbl_803D525C;
    fn_800554DC(lbl_80404EDC + 0x516c, c->frame);
    fn_80058188(o + 0x1bf0, c->frame);
    fn_802C6948((float)c->ms * 0.001f);
    fn_8006E140(o, c->frame);
    fn_8009FE00();
    fn_801BC2BC(c->mode == 0, (float)c->ms * 0.001f, c->frame);
    if (F(int, lbl_80404F64, 0x394)) fn_80254DB4(lbl_80405778);
    fn_8003BDDC(F(int, lbl_80404EDC, 0x54a0));
    if (F(char*, o, 0x38f4) && !F(int, o, 0x34)) fn_800995DC(F(char*, o, 0x38f4));
    if (F(int, o, 0x40)) {
        fn_8029992C(0, 0);
        if (!fn_8029989C(0)) {
            F(int, o, 0x40) = 0;
            fn_800680E4(o, -1, -1);
        }
    }
    if (F(int, F(char*, o, 0x3a0), 0x20) == 1) {
        int input = 0;
        if (lbl_804055C4->Held(0)) {
            lbl_804055C4->Clear(0);
            input = fn_801AB198();
        }
        float ft = lbl_803D5278;
        if (!input && !F(int, lbl_80404EDC, 0xe8)) F(float, lbl_80404EDC, 0xe4) += ft;
        else F(float, lbl_80404EDC, 0xe4) = 0.0f;
        if (F(float, lbl_80404EDC, 0xe4) > 30.0f) {
            F(int, lbl_80404EDC, 0xe8) = 1;
            fn_80260484(lbl_80405788);
            char* m = fn_802383FC(::operator new(0x14));
            int done = 0;
            fn_8023857C(m, lbl_8039AA7C[F(int, lbl_80404EDC, 0xfc)], 1);
            if (++F(int, lbl_80404EDC, 0xfc) > 3) F(int, lbl_80404EDC, 0xfc) = 0;
            fn_802384E8(m, fn_8004F378);
            while (!done && fn_802387BC(m, &done)) {}
            fn_802388AC(m);
            if (m) fn_80238424(m, 3);
            F(int, lbl_80404EDC, 0xe8) = 0;
            char* song = lbl_80399EDC[0];
            if (fn_80190E70(song)) fn_8025DC20(lbl_80405788, song, 1, 4.0f, 0.0f);
            F(int, lbl_80405788, 0x7c) = 0;
            F(float, lbl_80404EDC, 0xe4) = 0.0f;
            F(int, F(char*, o, 0x3a0), 0x20) = 1;
        }
    }
    if (!F(int, o, 0x28)) {
        if (F(int, lbl_80404F64, 0x398)) {
            for (unsigned i = 0; i < F(unsigned, F(char*, o, 0x3a0), 0x18); i++) {
                fn_80214814(lbl_8040572C + i * 0xe0);
                if (F(unsigned, F(char*, o, 0x3a0), 0x10) > F(unsigned, F(char*, o, 0x3a0), 0x18))
                    fn_80214814(lbl_8040572C + 0xe0);
                ((F32*)(o + 0x26bc + i * 0x38))[0] += dt * 0.4f;
                int pl = fn_80053F68(i);
                char* cam = lbl_8040572C + i * 0xe0;
                Vec3f top = F(Vec3f, cam, 0x40);
                Vec3f bottom = top;
                top.y += 1000.0f;
                Seg s;
                s.a = bottom;
                s.b = top;
                Vec3f hit;
                if (fn_802DD678(lbl_80405948, &s, &hit, 0)) {
                    F(int, o, 0x3870) = 1;
                    ((S32*)(o + 0x1ad4))[i] = 1;
                } else {
                    F(int, o, 0x3870) = 0;
                    ((S32*)(o + 0x1ad4))[i] = 0;
                }
                if (F(int, o, 0x3870)) {
                    float t = lbl_80404F6C + lbl_803D525C.frame * 1.5f;
                    lbl_80404F6C = t;
                    float w1 = fn_8018D424(t);
                    float w2 = fn_8018D424(t * 0.33f);
                    fn_802B3F2C(w2 * 2.1f + (w1 * 2.1f + ((F32*)(o + 0x1c08))[i]));
                }
                CamCtl* ctl = F(CamCtl*, lbl_8040572C + i * 0xe0, 0x80);
                int mode = ctl ? ctl->Mode() : 0;
                if (mode == 10 && fn_80054618(pl, 0x12, 0)) fn_800F6478(o + 0x2d18 + i * 0x260);
            }
        }
        fn_802F55DC(lbl_803A9380[6], 1.3333334f, lbl_803A9380[4], lbl_803A9380[5]);
        char* cams = lbl_8040572C;
        fn_802F591C(o + 0x1bac, cams);
        fn_802E8100(lbl_8040594C, cams);
        fn_802EC13C(lbl_80405950, cams);
        fn_802F3B00(lbl_803E0370);
        if (lbl_80405948) fn_802DD3E4(lbl_80405948, cams);
        if (lbl_804060DC) fn_802FC0DC(lbl_804060DC, cams);
        fn_802EE810(lbl_80405954, cams, 0);
        ((Widget*)F(char*, o, 0x388c))->Refresh();
        fn_80066C10(o);
        if (F(int, F(char*, o, 0x3a0), 4) == 0x2a) fn_80066D00(o);
        if (F(int, o, 0x40)) {
            fn_8029992C(0, 0);
            F(int, o, 0x3a4) = 0;
        }
        if (F(char*, o, 0x2c)) fn_80082F7C(F(char*, o, 0x2c));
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
        char* hud = F(char*, o, 0x388c);
        if (F(int, hud, 0x6cf14)) ((Widget*)hud)->s120();
    }
    if (F(int, o, 0x28)) return 0;
    fn_80278B1C(lbl_803D617C);
    if (F(int, o, 0x3a4) && !F(int, o, 0x40)) {
        fn_80068360(o);
        F(int, o, 0x3a4) = 0;
    }
    return 1;
}
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600020=1,0x80404EDC=0x92300000,0x923000e8=0,0x923000e4=0x42200000,0x923000fc=3 PPC_VRET=0 PPC_AFTER=fn_802387BC:a2+0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600020=1,0x92600004=0x2a,0x80404EDC=0x92300000,0x923000e8=0,0x923000e4=0x42200000,0x923000fc=1 PPC_VRET=0 PPC_RET=fn_802387BC=0
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600018=2,0x92600010=3,0x92600004=0x2a,a1+0x28=0,0x80404F64=0x92400000,0x92400398=1 PPC_VRET=10 PPC_RET=fn_80054618=1 PPC_SEEDSTUB=1
