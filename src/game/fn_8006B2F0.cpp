#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=4,0x92600004=0x34
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=1,0x92600004=1,0x80404EE4=0,0x80404EE8=0 PPC_RET=fn_8003D2E8=1,fn_8005F8AC=0x92800000
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=1,0x92600004=1,0x80404EE4=0,0x80404EE8=0 PPC_RET=fn_8003D2E8=1,fn_8005F8AC=0
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=2,0x92600004=1,0x80404EE4=0,0x80404EE8=0 PPC_RET=fn_8003D2E8=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=1,0x92600004=1,0x80404EE4=1,0x80404EE8=0 PPC_RET=fn_8005F8AC=0x92800000
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=1,0x92600004=1,0x80404EE4=0,0x80404EE8=1 PPC_RET=fn_8005F8AC=0
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=2,0x92600004=1,0x80404EE4=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,a1+0x388c=0x92700000,0x92600020=7
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=1
extern "C" {
extern S32 lbl_80404EE4;
extern S32 lbl_80404EE8;
void fn_80066AC8(void*, int);
int fn_8003D2E8(int);
}
struct Hud { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void Update(); virtual void v114b(); virtual void w115(); virtual void w116(); virtual void w117(); virtual void w118(); virtual void w119(); virtual void w120(); virtual void w121(); virtual void w122(); virtual void w123(); virtual void w124(); virtual void Refresh(); };
extern "C" Hud* fn_8005F8AC(void);
struct LevelInfo { S32 pad0; S32 world; char pad8[0x20 - 8]; S32 state; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x388c - 0x3a4]; GP(Hud) hud; };
// HUD state machine: tutorial step 4 of world 0x34 advances to 5; states 1/2 follow the two pause flags.
extern "C" void fn_8006B2F0(Game* g)
{
    g->hud->Update();
    if (g->info->state == 4 && g->info->world == 0x34) {
        g->info->state = 5;
        fn_80066AC8(g, 0);
        Hud* h = fn_8005F8AC();
        if (h) h->Refresh();
    }
    LevelInfo* in = g->info;
    if (in->state == 1 || in->state == 2) {
        if (!lbl_80404EE4 && !lbl_80404EE8) {
            if (fn_8003D2E8(0)) {
                Hud* h = fn_8005F8AC();
                if (h) {
                    g->info->state = 2;
                    fn_80066AC8(g, 0);
                    h->Refresh();
                }
            }
            if (g->info->state == 1) fn_80066AC8(g, 0);
        } else if (in->state == 1) {
            fn_80066AC8(g, 0);
            if (lbl_80404EE4 || lbl_80404EE8) g->info->state = 2;
            Hud* h = fn_8005F8AC();
            if (h) h->Refresh();
        }
    }
}
