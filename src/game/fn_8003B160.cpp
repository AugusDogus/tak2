#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
struct LightMgr {
    char pad[0x30];
    S32 enabled;                    // +0x30
    S32 pad2;
    S32 ambient;                    // +0x38
    bool AmbientOn() {
        bool r = false;
        if (enabled && ambient) r = true;
        return r;
    }
};
struct CamMode {
    char pad[0xc];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Id();               // vtable +0x28
};
struct Clock { char pad[0x48]; S32 limit; };
struct StateStack { GP(void) items[8]; GP(void)& operator[](int i) { return items[i]; } };
struct Cutscene {
    GP(void) file;                // +0x0
    GP(void) data;                // +0x4
    GP(void) size;                // +0x8
    S32 script;                   // +0xc
    char pad10[0x4];
    F32 start;                    // +0x14
    char pad18[0x4];
    F32 time;                     // +0x1c
    char name[0x20];              // +0x20
    GP(void) group;               // +0x40
    char pad44[0x8];
    U32 flags;                    // +0x4c
    char pad50[0x14];
    S32 camera;                   // +0x64
    S32 oldMode;                  // +0x68
    Vec3f oldPos;                 // +0x6c
    F32 oldF14;                   // +0x78
    F32 oldF18;                   // +0x7c
    S8 movie;                     // +0x80
    char pad81[0x2b];
    Vec3f playerPos;              // +0xac
    F32 playerYaw;                // +0xb8
    F32 m[16];                    // +0xbc
};
struct Cam { char pad[0x70]; char modes[0x10]; GP(CamMode) mode; char pad84[0x5c]; void* Modes() { return modes; } };
static inline int ModeId(CamMode* m) {
    int id;
    if (!m) id = 0;
    else id = m->Id();
    return id;
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(Cam) gCameraMgr;              // spawn point table (0xe0-byte entries)
extern LightMgr lbl_803D617C;
extern char lbl_8034BB90[];             // ""
extern char lbl_8034BD74[];             // "cutscene.cut"
extern char lbl_8034BD84[];             // "1000"
extern char lbl_8034BD8C[];             // "GSJibFrg"
extern F32 lbl_8034BD98[];      // 1.0
extern F32 lbl_8034BD9C[];      // 0.0
extern const F32 lbl_8034BDA0[];      // 2.8
extern GP(void) lbl_80404E74;
extern S32 lbl_80405684;
extern Clock gTime;
int fn_801B914C(void*, int, int, int, S32*);  // file loaded?
int FileHandle__Close(void*, int);           // release file request
void fn_80273A2C(void);
void fn_802739E4(int);
void* Database__LoadFromMemory(const char*, void*, void*, int, int, int);   // load resource group
void fn_80273A54(void);
void* CameraList_Find(void*, int);
Vec3f* fn_80217598(void*);
char* SceneMgr__FindSceneByType(int);                 // camera
int fn_8013D230(void*);                 // state id
int dblFindSection(int, const char*, void*, S32*);
void fn_8003AAE8(void);                 // collect curve libraries
void fn_802752B8(int);
int fn_8003B6A0(Cutscene*);
void fn_8003B564(Cutscene*, int);
int Fade__IsFadingOut(int);
int fn_80299838(int);
void fn_8003C25C(Cutscene*);
int strcasecmp(const char*, const char*);   // strcmp
}
static inline char* PlayerOf(char* g, unsigned i) {
    Globals* G = (Globals*)g;
    return i < G->count ? G->players[i] : 0;
}

static inline int State(char* q) {
    return fn_8013D230(F(StateStack, q, 0x40c)[F(S32, q, 0x32c)]);
}

// Finish starting a cutscene once its file is loaded: register the script resources, save
// the camera/player state it will change, set up audio and the script; 0 on failure.
extern "C" int fn_8003B160(Cutscene* p) {
    int size;
    if (!fn_801B914C(p->file, 0, 0, 0, &size)) return 0;
    p->flags &= ~0x400;
    FileHandle__Close(p->file, 0);
    p->file = 0;
    fn_80273A2C();
    fn_802739E4(4);
    p->group = Database__LoadFromMemory(lbl_8034BD74, p->data, p->size, 0, 0, 0);
    fn_80273A54();
    if (!p->group) goto fail;
    p->data = 0;
    p->movie = lbl_8034BB90[0];
    if (lbl_803D617C.AmbientOn()) p->flags |= 0x200;
    if (!(p->flags & 0x21000)) {
        p->oldMode = ModeId(gCameraMgr[p->camera].mode);
        p->oldPos = *fn_80217598(CameraList_Find(gCameraMgr[p->camera].Modes(), 4));
        p->oldF14 = F(F32, SceneMgr__FindSceneByType(0), 0x14);
        p->oldF18 = F(F32, SceneMgr__FindSceneByType(0), 0x18);
    }
    {
        char* g = gWorld;
        p->flags &= ~0x20000;
        p->playerPos = F(Vec3f, PlayerOf(g, 0), 0x34);
        p->playerYaw = F(F32, PlayerOf(g, 0), 0x36c);
        F32* m = p->m;
        float one = lbl_8034BD98[0];
        m[0] = one;
        float zero = lbl_8034BD9C[0];
        m[1] = zero;
        m[2] = zero;
        m[3] = zero;
        m[4] = zero;
        m[5] = one;
        m[6] = zero;
        m[7] = zero;
        m[8] = zero;
        m[9] = zero;
        m[10] = one;
        m[11] = zero;
        m[12] = zero;
        m[13] = zero;
        m[14] = zero;
        m[15] = one;
        if (F(S32, PlayerOf(g, 0), 0x32c) == 0xb && State(PlayerOf(g, 0)) == 0xd) {
            p->oldMode = 10;
            p->flags |= 0x40000;
        }
    }
    {
        int unused;
        p->script = dblFindSection(0x403, lbl_8034BD84, p->group, &unused);
    }
    if (dblFindSection(0x100, lbl_8034BD84, p->group, 0)) lbl_80404E74 = p->group;
    fn_8003AAE8();
    if (p->flags & 0x2000) {
        fn_802752B8(1);
        lbl_80405684 = 1;
    }
    if (!fn_8003B6A0(p)) {
    fail:
        fn_8003B564(p, 1);
        return 0;
    }
    fn_802752B8(0);
    lbl_80405684 = 0;
    gTime.limit = 100000;
    if (Fade__IsFadingOut(0) || fn_80299838(0)) p->flags |= 1;
    if ((p->flags & 1) && !Fade__IsFadingOut(0) && !fn_80299838(0)) {
        fn_8003C25C(p);
        p->flags |= 4;
    }
    p->time = p->start;
    if (!strcasecmp(p->name, lbl_8034BD8C)) p->time = lbl_8034BDA0[0];
    return 1;
}
