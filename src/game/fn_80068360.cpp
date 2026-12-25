#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x3a8=1,a1+0x388c=0x92600000,0x9266CF28=0,a1+0x3890=0x92700000,0x803D5298=1,0x803D529C=2,a1+0x3a0=0x92800000,0x92800010=1,a1+0x3ac=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x3a8=1,a1+0x388c=0x92600000,0x9266CF28=0,a1+0x3890=0x92700000,0x803D5298=1,0x803D529C=2,a1+0x3a0=0x92800000,0x92800010=1,a1+0x3ac=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80405788;
extern GP(char) lbl_80404EDC;
int fn_80066B3C(void*);
void fn_80066AC8(void*, int);
void fn_8025B510(char*, int);
void fn_8025B5C0(char*, int);
void fn_802605D0(char*, float);
void fn_801C0F1C(void);
void fn_80266860(void);
void fn_8026686C(void);
void fn_802D1DAC(int);
void fn_802D1BC4(int, int);
}
// Frame clock: SetMode undoes the scaling of the old mode, then enters the new one (the entry code of modes 1 and 2 is unused here).
struct Fade {
    char pad[0x28]; F32 level; char pad2c[0x3c - 0x2c]; S32 mode; S32 steps;
    void SetMode(int m, int n = 0)
    {
        switch (mode) {
        case 0: level = 0.017f; break;
        case 1: for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        case 2: for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        }
        switch (m) {
        case 3: mode = 3; break;
        case 0: mode = 0; level = 0.0f; break;
        case 1: mode = 1; steps = n; for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        case 2: mode = 2; steps = n; for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        }
    }
};
extern "C" Fade lbl_803D525C;
struct Obj { char pad[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void Enable(int); };
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual int Active(unsigned); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Obj* Get(unsigned); };
extern "C" Pads* lbl_804055C4;
struct Hud { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void Pause(); virtual void Resume(); };
struct LevelInfo { char pad[0x10]; U32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3fc - 0x3a4]; F32 fadeA; F32 pad400; F32 fadeB; };
// Apply a queued pause change (+0x3a8 on, +0x3ac HUD, +0x3b0 sound): fade, pads, HUD and music (owns its literals).
extern "C" void fn_80068360(Game* g)
{
    int on = F(int, g, 0x3a8);
    int hud = F(int, g, 0x3ac);
    int snd = F(int, g, 0x3b0);
    if (on) {
        if (F(int, F(char*, g, 0x388c), 0x6cf28) == 0) {
            if (F(int, g, 0x34) == 0) {
                F(int, g, 0x38) = fn_80066B3C(g) ^ 1;
                F(int, g, 0x34) = 1;
            }
            F(int, F(char*, g, 0x388c), 0x6cf10) = hud;
            lbl_803D525C.SetMode(0);
            g->fadeB = 0.0f;
            g->fadeA = 0.0f;
            if (snd) {
                fn_8025B510(lbl_80405788, 0);
                fn_802605D0(lbl_80405788, F(float, lbl_80404EDC, 0x140) * 0.25f);
                fn_801C0F1C();
                fn_80266860();
            }
            for (unsigned i = 0; i < g->info->players; ) lbl_804055C4->Get(i++)->Enable(1);
            fn_80066AC8(g, 0);
            if (hud) {
                F(int, F(char*, g, 0x388c), 0x6cf28) = 1;
                F(Hud*, g, 0x388c)->Pause();
                fn_802D1DAC(F(int, F(char*, g, 0x388c), 0x6d09c));
            } else
                F(Hud*, g, 0x388c)->Resume();
            F(int, F(char*, g, 0x388c), 0x6cf28) = hud;
        } else if (hud == 0)
            F(Hud*, g, 0x388c)->Resume();
    } else {
        F(int, g, 0x34) = 0;
        F(int, F(char*, g, 0x388c), 0x6cf10) = 0;
        lbl_803D525C.SetMode(3);
        g->fadeB = 1.0f;
        g->fadeA = 1.0f;
        if (snd) {
            fn_802605D0(lbl_80405788, F(float, lbl_80404EDC, 0x140));
            fn_8025B5C0(lbl_80405788, 1);
            fn_801C0F1C();
            fn_8026686C();
        }
        if (F(int, g, 0x38) == 0) fn_80066AC8(g, 1);
        F(Hud*, g, 0x388c)->Resume();
        int s = F(int, F(char*, g, 0x388c), 0x6d09c);
        if (s) fn_802D1BC4(s, 0);
    }
}
