#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Level table entry (0x34 bytes at gLevels).
struct Level { char pad[8]; GP(char) name; char pad0c[8]; S32 sky; char pad18[8]; U32 flags; char pad24[4]; F32 loadValue; char pad2c[4]; S32 water; };
struct Clock {
    S32 f0; S32 f4; U32 f8; S32 fc; U32 frameMs; S32 f14; S32 f18; F32 frame; F32 f20; F32 f24; F32 rate; F32 f2c; F32 f30; char pad[8]; S32 mode; char pad40[8]; U32 f48;
    void Reset()
    {
        unsigned ms = 17;
        f0 = 0;
        f8 = 0;
        frameMs = ms;
        f14 = 0;
        f18 = 0;
        frame = (float)frameMs * 0.001f;
        f20 = 0.0f;
        f24 = 0.0f;
        rate = frame;
        f2c = 0.0f;
        f30 = 0.0f;
        mode = 3;
    }
};
struct Name { GP(char) name; S32 id; };
struct Info { S32 f0; S32 level; S32 actors[2]; U32 count; U32 extra; char pad18[8]; S32 mode; S32 f24; F32 volA; F32 volB; };
struct Save { char pad[0xe4]; F32 fe4; S32 fe8; S32 fec; S32 noMusic; S32 actorA; S32 actorB; char padfc[0x15c - 0xfc]; char vars[0x549c - 0x15c]; char f549c[8]; S32 f54a4; };
struct Flag { char pad[0x38]; S32 f38; };
struct Hud { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void Load(); };
struct Menu8 { char pad[8]; virtual void v0(); virtual void v1(); virtual void Load(char*); };
struct Menu198 { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void Load(char*); };
struct V18 { char pad[0x18]; virtual void Dtor(int); };
struct Vis { char pad[4]; S32 f4; };
struct Player { char pad[0x80]; GP(char) model; char pad84[0x5bf8 - 0x84]; GP(char) f5bf8; };
struct Screen { char pad[0x6cf38]; char title[0x6d09c - 0x6cf38]; GP(char) text; };
struct World {
    char pad0[4]; char f4[0x2c - 4]; GP(char) f2c; char pad30[0x44 - 0x30]; S32 f44; S32 f48[2]; S32 f50; char f54[0x6c - 0x54]; char f6c[0x394 - 0x6c];
    S32 f394[2]; char pad39c[4]; GP(Info) info; char pad3a4[0x3d0 - 0x3a4]; GP(char) views[2]; S32 viewCount; GP(Player) players[2]; U32 playerCount; char pad3e8[0x40c - 0x3e8];
    S32 f40c; char pad410[0x1684 - 0x410]; char f1684[0x1bbc - 0x1684]; F32 f1bbc; char pad1bc0[0x3878 - 0x1bc0]; GP(Menu8) f3878; GP(Menu198) f387c; GP(Menu198) f3880; char pad3884[0x388c - 0x3884];
    GP(Hud) hud; char pad3890[0x38e0 - 0x3890]; GP(char) surf[5]; GP(V18) f38f4; GP(Vis) f38f8; GP(char) f38fc; S32 f3900; char pad3904[0x3910 - 0x3904]; S32 f3910;
    Screen* Scr() { return (Screen*)(Hud*)hud; }
};
extern "C" {
extern Level gLevels[];
extern Clock gTime;
extern Name lbl_8039AA98[];              // sound bank names and ids
extern int lbl_80404EE8, lbl_80404EE4, lbl_804058C8, lbl_80405684;
extern int lbl_8040576C, lbl_804056EC, lbl_804056F8, lbl_804056FC, lbl_804056F0, lbl_804056F4;
extern int lbl_80405700, lbl_80405704, lbl_80405708, lbl_8040570C, lbl_804056E8;
extern S32 gRequestedLevel[];              // save header, first word is the level
extern GP(Save) gGame;               // save data
extern GP(World) gWorld;
extern GP(char) gActorMgr;
extern GP(char) gTuning;
extern GP(char) gSurfaceMaterials;
extern GP(char) gSurfaces;
extern GP(char) gWater;
extern GP(char) gSplashes;
extern GP(char) gSound;
extern char gScriptSystem[], gDataPath[], lbl_803E0370[], gEvents[], lbl_803D5328[];
extern char lbl_803D3C58[], lbl_803E0300[];
extern Flag lbl_803D617C;
int Profiler_SetName(int, const char*, int);
void fn_802752B8(int);
void fn_801B8A0C(void);
void ts_Init(void*);
void fn_80070DB8(void*);
int fn_8028C864(const char*);                  // load particle library
void fn_802C78D8(const char*);
void fn_80055000(void*, char*, int);
void fn_80056064(void*, float);
int fn_8006D1E4(void*);
unsigned fn_801BC6C4(void);
void LoadIdleCallback(void);                  // keep the loading screen alive
void fn_8006D858(void*, int);
char* CWorld_GetLevelDir(void*);
int fn_80055E38(void*, char*);
void VariableContext__LoadWorldDbv(void*);
void fn_802D237C(float, float);
char* CActorMgr_ctor(void*);
void Profiler__InitStageTimingBars(void*);
char* fn_800879A0(void*);
char* fn_8008871C(void*);
char* fn_801CD958(void*);
int fn_801CADA8(void*);
int LoadContext__SetBasePath(void*, char*);
void fn_8004F318(void);
void DisplayShake__Reset(void*);
void fn_802B3F94(int);
void fn_80053FF4(void);
void fn_80070900(void);
void CEventDispatcher_Init(void*, int, void (*)(void));
void CEventDispatcher_Register(void*, char*, int);
void EventNameRegistry__Initialize(void*, int, int, int);
void EventAddName(void*, char*, int);
int fn_8006A5AC(void*);
int fn_80067A48(void*, int);
int fn_80068928(void*);
int fn_80069F40(void*);
int CWorld_LoadEffects(void*);
int fn_8006CAD8(void*);
void fn_8006D308(void*);
void fn_801CE824(void*, char*);
char* CSurfaceTable_FindType(void*, char*, int);
void fn_801B4D80(void*);
void fn_802E7B90(void*);
void Profiler_Start(int);                   // profiler begin
void Profiler_Stop(int);                   // profiler end
int fn_8006800C(void*, void*);
int fn_802DD1E0(void*, void*);
int fn_802FBDB4(void*, void*);
void fn_800669A0(void*);
void fn_8006E660(void*);
int fn_8006A754(void*, int, int);
int fn_80087A0C(void*, char*);
void fn_801CD1E0(void*, int, char*, char*);
int fn_80067FA8(void*, char*);
int strcat(char*, char*);          // strcat
char* fn_800994A0(void*, char*);
char* fn_80082AB4(void*);
void Water__AddInteractingActor(char*, char*, float, float);
int fn_80068B68(void*);
int Audio__SetMasterSfxVolume(void*, float);
int Audio__SetMasterMusicVolume(void*, float);
int Audio__SetMasterDialogVolume(void*, float);
void fn_8006D520(void*, int);
void fn_802992A8(int);
void fn_8011C6CC(void*);
void fn_8007177C(int, void*);
void fn_801C6760(void*);
void Environment__ClearEntityList(void*);
void fn_8006D18C(void*);
void fn_80066AC8(void*, int);
void fn_80056A40(void*);
void fn_8006CAFC(void);
void fn_8006CBD8(void);
void fn_80299138(int, void (*)(void), char*);
char* fn_8029ABE0(void*);
void fn_8029C088(void*, int);
void fn_8029A88C(void*);
void fn_802F7BEC(void*, int);
void fn_80070A18(void*);
void TextureAnim__SetAllEnabled(int);
void Fade__KillAll(void);
void fn_80299590(int, int, int);
void PersistentData__SetValue(void*, char*, char*, int, int);
void fn_802D6DF4(void*);
void CTextItem_SetText(void*, char*);
float GetScreenWidthF(void);
float GetScreenHeightF(void);
void CMenuItem_SetPos(void*, float, float);
void fn_802D89C8(void*, float, float, float, float, float);
void CMenuItem_SetSize(void*, float, float);
void fn_802D3EAC(void*);
void Sphere__EnsureAnimSet(void*, int);
void fn_802C71CC(void*, int);
void fn_802C6DA8(void*, float, float);
void UiAnimator__Restart(void*, int);
void fn_80278B1C(void*);
char* fn_8028B3F8(void);
char* ShadowMgr__CreateShadow(void*, char*, float);
void fn_8029D5BC(void*, int);
}

// Load the current level into the world o. Returns 0 if a required part fails to load.
extern "C" int CWorld_Load(World* o)
{
    if (lbl_80404EE8 && lbl_80404EE4) o->info->mode = 7;
    if (!o->info->mode) o->info->mode = 1;
    o->info->level = gRequestedLevel[0];
    o->info->actors[0] = gGame->actorA;
    int music = 0;
    unsigned fl = gLevels[gWorld->info->level].flags;
    if ((fl & 0x10) || (gGame->noMusic && (fl & 0x40))) music = 1;
    if (music) {
        o->info->actors[1] = gGame->actorB;
        o->info->count = 2;
    } else {
        o->info->count = 1;
    }
    lbl_804058C8 = 0;
    Profiler_SetName(0x22, "Game logic", 0);
    Profiler_SetName(0x23, "Engine advance", 0);
    Profiler_SetName(0x24, "Render manager", 0);
    Profiler_SetName(0x25, "Env. actor init", 0);
    Profiler_SetName(0x26, "Water init", 0);
    fn_802752B8(1);
    lbl_80405684 = 1;
    fn_801B8A0C();
    ts_Init(gScriptSystem);
    fn_80070DB8(o);
    if (!fn_8028C864("particles\\Tak2Particles.dbl")) return 0;
    fn_802C78D8("fonts\\karavan");
    if (gLevels[o->info->level].flags & 0x80) fn_80055000(gGame->vars, "takanimal", 0);
    fn_80056064(gGame->f549c, gLevels[o->info->level].loadValue);
    fn_8006D1E4(o);
    fn_801BC6C4();
    LoadIdleCallback();
    fn_8006D858(o, 0x200);
    LoadIdleCallback();
    fn_80055E38(gGame->f549c, CWorld_GetLevelDir(o));
    VariableContext__LoadWorldDbv(CWorld_GetLevelDir(o));
    fn_802D237C(640.0f, 480.0f);
    switch (gLevels[o->info->level].water) {
    case 0:
        break;
    case 2:
        if (!fn_8028C864("particles\\Tak2DirtyWaterParticles.dbl")) return 0;
        break;
    case 1:
        if (!fn_8028C864("particles\\Tak2WaterParticles.dbl")) return 0;
        break;
    }
    LoadIdleCallback();
    o->hud->Load();
    LoadIdleCallback();
    gActorMgr = CActorMgr_ctor(::operator new(0xdc));
    Profiler__InitStageTimingBars(gActorMgr);
    LoadIdleCallback();
    o->f38f8 = (Vis*)fn_800879A0(::operator new(8));
    o->f38fc = fn_8008871C(::operator new(1));
    gTuning = fn_801CD958(::operator new(4));
    fn_801CADA8(gDataPath);
    LoadContext__SetBasePath(gDataPath, "");
    fn_8004F318();
    o->f44 = 2;
    o->f50 = 0;
    for (int i = 0; i < 2; i++) o->f48[i] = 0;
    LoadIdleCallback();
    DisplayShake__Reset(lbl_803E0370);
    fn_802B3F94(gLevels[o->info->level].sky);
    fn_80053FF4();
    CEventDispatcher_Init(gEvents, 0xffff0000, fn_80070900);
    CEventDispatcher_Register(gEvents, o->f4, 0x40000);
    EventNameRegistry__Initialize(lbl_803D5328, -0x101, -2, -1);
    for (int i = 0; lbl_8039AA98[i].name; i++) EventAddName(lbl_803D5328, lbl_8039AA98[i].name, lbl_8039AA98[i].id);
    LoadIdleCallback();
    lbl_8040576C = 0x23;
    lbl_804056EC = 0xffff0054;
    lbl_804056F8 = 0x20027;
    lbl_804056FC = 0x20061;
    lbl_804056F0 = 0x2000f;
    lbl_804056F4 = 0x30037;
    lbl_80405700 = 0x200be;
    lbl_80405704 = 0x200bf;
    lbl_80405708 = 0x20000;
    lbl_8040570C = 0xffff;
    lbl_804056E8 = 0x2002d;
    if (!fn_8006A5AC(o)) return 0;
    LoadIdleCallback();
    if (!fn_80067A48(o, o->info->level)) return 0;
    LoadIdleCallback();
    if (!fn_80068928(o)) return 0;
    LoadIdleCallback();
    if (!fn_80069F40(o)) return 0;
    LoadIdleCallback();
    if (!CWorld_LoadEffects(o)) return 0;
    LoadIdleCallback();
    if (!fn_8006CAD8(o)) return 0;
    LoadIdleCallback();
    fn_8006D308(o);
    LoadIdleCallback();
    fn_801CE824(gSurfaceMaterials, "tables\\SurfSurf.tbd");
    o->surf[0] = CSurfaceTable_FindType(gSurfaces, "Hot", -1);
    o->surf[1] = CSurfaceTable_FindType(gSurfaces, "Lava", -1);
    o->surf[2] = CSurfaceTable_FindType(gSurfaces, "Slow", -1);
    o->surf[3] = CSurfaceTable_FindType(gSurfaces, "IceSlide", -1);
    o->surf[4] = CSurfaceTable_FindType(gSurfaces, "Mud", -1);
    LoadIdleCallback();
    fn_801B4D80(lbl_803D3C58);
    fn_802E7B90(lbl_803E0300);
    Profiler_Start(0x26);
    char box[0x100];
    fn_8006800C(o, box);
    fn_802DD1E0(gWater, box);
    LoadIdleCallback();
    fn_802FBDB4(gSplashes, box);
    LoadIdleCallback();
    Profiler_Stop(0x26);
    if (o->f3878 && o->info->level == 0x34) {
        o->f3878->Load("shell\\frontend.dbl");
        o->f387c->Load("shell\\gadgets.dbl");
        o->f3880->Load("shell\\gadgets.dbl");
    }
    fn_800669A0(o);
    fn_8006E660(o);
    gGame->fe8 = 0;
    gGame->fe4 = 0.0f;
    LoadIdleCallback();
    unsigned i;
    for (i = 0; i < o->info->count; i++) {
        int keep = (gLevels[o->info->level].flags >> 7) & 1;
        if (!keep && o->info->actors[i]) o->info->actors[i] = 0;
        fn_8006A754(o, o->info->actors[i], 1);
    }
    for (i = o->info->count; i < o->info->count + o->info->extra; i++) fn_8006A754(o, o->info->actors[i], 0);
    LoadIdleCallback();
    int ok = 1;
    Profiler_Start(0x25);
    o->f3900 = 0;
    fn_80087A0C(o->f38f8, CWorld_GetLevelDir(o));
    Profiler_Stop(0x25);
    fn_801CD1E0(gDataPath, o->info->count + o->info->extra, o->f54, o->f6c);
    LoadIdleCallback();
    char name[0x100];
    fn_80067FA8(o, name);
    strcat(name, CWorld_GetLevelDir(o));
    char* w = fn_800994A0(::operator new(0x1e8), name);
    o->f38f4 = (V18*)w;
    if (!F(int, w, 0x118)) ok = 0;
    if (!ok) {
        if (w) ((V18*)w)->Dtor(3);
        o->f38f4 = 0;
    }
    LoadIdleCallback();
    if (o->info->level == 0x2e || o->info->level == 0x33) o->f2c = fn_80082AB4(::operator new(0x44));
    for (unsigned i = 0; i < o->playerCount; i++) {
        Player* p = o->players[i];
        if (p) Water__AddInteractingActor(gWater, (char*)p, 15.0f, 0.6f);
    }
    LoadIdleCallback();
    if (!fn_80068B68(o)) return 0;
    LoadIdleCallback();
    LoadIdleCallback();
    Audio__SetMasterSfxVolume(gSound, o->info->volA);
    Audio__SetMasterMusicVolume(gSound, o->info->volB);
    Audio__SetMasterDialogVolume(gSound, o->info->volA);
    fn_8006D520(o, 1);
    gTime.Reset();
    LoadIdleCallback();
    fn_802992A8(2);
    o->f1bbc = 0.0f;
    LoadIdleCallback();
    o->f40c = 0;
    fn_8011C6CC(o->players[0]->f5bf8);
    LoadIdleCallback();
    fn_8007177C(gGame->f54a4, o->f38f8);
    LoadIdleCallback();
    o->f38f8->f4 = 0;
    fn_801C6760(CWorld_GetLevelDir(o));
    fn_802752B8(0);
    lbl_80405684 = 0;
    LoadIdleCallback();
    Environment__ClearEntityList(o->f38f8);
    fn_8006D18C(o);
    if (gRequestedLevel[0] == 0x34) fn_80066AC8(o, 0);
    fn_80056A40(gGame->f549c);
    fn_80299138(1, fn_8006CAFC, (char*)o);
    fn_80299138(4, fn_8006CBD8, (char*)o);
    for (int i = 0; i < o->viewCount; i++) {
        if (F(int, fn_8029ABE0(o->views[i]), 0x31c) == 1) fn_8029C088(o->views[i], 0);
        else fn_8029C088(o->views[i], 1);
        fn_8029A88C(o->views[i]);
    }
    fn_802F7BEC(o->f1684, 1);
    fn_80070A18(o);
    TextureAnim__SetAllEnabled(1);
    lbl_804058C8 = 1;
    Fade__KillAll();
    fn_80299590(2, 0, 0);
    o->f3910 = o->f40c + 3;
    PersistentData__SetValue(gGame->vars, "visited", "", o->info->level, 1);
    fn_80055000(gGame->vars, "savegameDisabled", 0);
    if (o->info->mode == 7) {
        fn_802D6DF4(o->Scr()->title);
        CTextItem_SetText(o->Scr()->title, gLevels[o->info->level].name);
        char* txt = o->Scr()->title;
        float x = GetScreenWidthF() * 0.5f;
        CMenuItem_SetPos(txt, x, GetScreenHeightF() * 0.85f);
        fn_802D89C8(o->Scr()->title, 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
        CMenuItem_SetSize(o->Scr()->title, 0.5f, 0.5f);
        fn_802D3EAC(o->Scr()->title);
        Sphere__EnsureAnimSet(o->Scr()->title, 0);
        fn_802C71CC(o->Scr()->text + 0x304, 1);
        fn_802C6DA8(o->Scr()->text + 0x304, 0.0f, 1.0f);
        fn_802C6DA8(o->Scr()->text + 0x304, 2.0f, 1.0f);
        fn_802C6DA8(o->Scr()->text + 0x304, 5.0f, 0.0f);
        UiAnimator__Restart(o->Scr()->text + 0x304, 0);
    }
    for (i = 0; i < 2; i++) o->f394[i] = 1;
    lbl_803D617C.f38 = 1;
    fn_80278B1C(&lbl_803D617C);
    char* sh = fn_8028B3F8();
    if (sh) {
        for (unsigned i = 0; i < o->playerCount; i++) {
            Player* p = o->players[i];
            if (p) fn_8029D5BC(ShadowMgr__CreateShadow(p->model, sh, 1.0f), 1);
        }
    }
    Clock* c = &gTime;
    if (c->f8 > c->f48) c->f8 -= c->f48;
    return 1;
}
