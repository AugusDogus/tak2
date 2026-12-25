#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3i { int x, y, z; };
struct Track { int pad0; int level; int size; char rest[0xa0 - 0xc]; };
struct Layout {
    int magic; char pad4[0x24 - 4]; int off0, off1, off2; int pad30[2]; int off3, off4; int level; int lang;
    V3i pos; char pad54[0x5c - 0x54]; int zoff; char pad60[0x68 - 0x60]; float vol1; float vol0;
    char pad70[0x98 - 0x70]; int a; int b;
};
struct Fade { int i0, i1, i2, i3, i4, i5, i6; float f0, f1, f2, f3, f4, f5, f6, f7; int pad3c; int steps; int on; };
struct FadeRec { int i0, i1, i2, i3, i4, i5, i6; float f0, f1, f2, f3, f4, f5, f6, f7; int steps; unsigned on : 1; };
struct Mtx9 { float m[9]; Mtx9& operator=(const Mtx9& o) { m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8]; return *this; } };
struct Cam { char pad[0x40]; V3i p40; Mtx9 m4c; char pad70[0x88 - 0x70]; float f88; float f8c; char pad90[4]; V3i p94; Mtx9 ma0; };
struct Gl { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void Load(char*, int); };
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual int Active(unsigned); virtual void v7(); virtual void v8(); virtual void v9();
    virtual char* Get(unsigned); };
extern "C" {
extern int gRequestedLevel[];
extern Fade gTime;
extern char gScriptSystem[];
extern char gEvents[];
extern char* gGame;
extern char* gSound;
extern char* gActorMgr;
extern Pads* gInput;
void fn_80071000(char*);
int fn_80071190(char*, int);
void fn_80071290(char*, int);
char* fn_801CF2D0(char*, char*);
void fn_800732C8(char*, int);
void fn_80072F18(char*, char*, char*);
void fn_80275C04(char*, int);
void fn_80215158(Cam*, float);
char* CameraList_Find(char*, int);
int fn_80214620(char*, int);
void fn_800FC350(void);
void fn_80214814(Cam*);
void fn_80070A14(void*);
void fn_802A52C8(char*, int);
int Audio__SetMasterSfxVolume(char*, float);
int Audio__SetMasterMusicVolume(char*, float);
float fn_8025BB94(char*);
int Audio__SetMasterDialogVolume(char*, float);
void fn_8023E3A4(char*);
void fn_801CA8D4(char*, int, int*, char*);
}
struct LevelInfo { char pad[0x10]; int players; };
struct Globals { char pad0[0x3a0]; LevelInfo* info; char pad3a4[0x3dc - 0x3a4]; char* players[2]; unsigned count;
    char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" Gl* gWorld;
#define G ((Globals*)gWorld)
#define L F(Layout*, o, 0x20)
#define D F(char*, o, 0x18)
// Apply a loaded save record: actors, global state, fade, camera, settings and volumes (owns its literals).
extern "C" void fn_8007233C(char* o)
{
    Track* tr = F(Track*, o, 0x30);
    fn_80071000(o);
    int t = fn_80071190(o, gRequestedLevel[0]);
    tr += t;
    F(Track*, o, 0x20) = tr;
    fn_80071290(o, tr->size);
    D = fn_801CF2D0(F(char*, o, 0x1c) + L->zoff, D);
    if (F(int, o, 0x50)) fn_800732C8(o, 0x10000000);
    else fn_800732C8(o, 0x20000000);
    fn_80072F18(o, D + L->off1, D + L->off2);
    gWorld->Load(D + L->off0, 0);
    fn_80275C04(D + L->off3, 0);
    FadeRec* r = (FadeRec*)(D + L->off4);
    Fade* f = &gTime;
    f->i0 = r->i0;
    f->i1 = r->i1;
    f->i2 = r->i2;
    f->i3 = r->i3;
    f->i4 = r->i4;
    f->i5 = r->i5;
    f->i6 = r->i6;
    f->f0 = r->f0;
    f->f1 = r->f1;
    f->f2 = r->f2;
    f->f3 = r->f3;
    f->f4 = r->f4;
    f->f5 = r->f5;
    f->f6 = r->f6;
    f->f7 = r->f7;
    f->steps = r->steps;
    f->on = r->on;
    Cam* cam = F(Cam*, G->Get(0), 0x5bc4);
    char* trk = (char*)cam + 0x70;
    fn_80215158(cam, 0.001f);
    F(V3i, CameraList_Find(trk, 10), 0x30) = L->pos;
    if (fn_80214620(trk, 10)) {
        cam->f8c = cam->f88;
        cam->p94 = cam->p40;
        cam->ma0 = cam->m4c;
    }
    CameraList_Find(trk, 10);
    fn_800FC350();
    fn_80214814(cam);
    fn_80215158(cam, 0.5f);
    if (F(int, o, 0x4c) == 0) fn_80070A14(gWorld);
    fn_802A52C8(gScriptSystem, L->lang);
    if (F(int, o, 0x4c) == 0 && F(int, o, 0x50) == 0) {
        char* s = gGame + 0x114;
        Pads* pads = gInput;
        F(int, s, 0x30) = L->a;
        F(int, s, 0x34) = L->b;
        F(float, s, 0x28) = L->vol0;
        F(float, s, 0x2c) = L->vol1;
        if (pads->Active(0)) F(int, gInput->Get(0), 0xe4) = L->b;
        Audio__SetMasterSfxVolume(gSound, L->vol0);
        Audio__SetMasterMusicVolume(gSound, L->vol1);
        char* l = gSound;
        Audio__SetMasterDialogVolume(l, fn_8025BB94(l));
    }
    F(int, o, 0x4c) = 0;
    fn_80071000(o);
    int i = 0;
    fn_8023E3A4(gActorMgr + 0x14);
    if (i < G->info->players) do {
        char* p = G->Get(i);
        int v = F(int, p, 0x60fc);
        fn_801CA8D4(gEvents, 0xc0039, &v, p);
    } while (++i < G->info->players);
}
