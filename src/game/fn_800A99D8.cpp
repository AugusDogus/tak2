#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator&(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
    Flags operator~() const { Flags r(~v); return r; }
    void operator|=(const Flags& o) { v |= o.v; }
    void operator&=(const Flags& o) { v &= o.v; }
};
struct TriggerType { GP(char) name; S32 kind; U32 flags; S32 fc, f10, f14, f18, group; };
struct Mtx44 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Instance { char p0[0x10]; Mtx44 mtx; };
struct World { S32 f0, level; char p8[8]; S32 players; };
struct Game { char p0[0x3a0]; GP(World) world; };
struct Hideable { char p0[0x30]; VS8(a) VS3(b) virtual void Hide(int); };
extern "C" {
extern Flags lbl_80405C00, lbl_80405BD8, kLayer00400000, lbl_80405BD4, lbl_80405BDC, lbl_80405BF8, kLayer1FBFFFFF;
extern TriggerType lbl_803A0E18[];                                  // trigger types, ends at an empty name
}
struct Trigger {
    char p0[0x194];
    char handle[0x37c - 0x194];
    U32 f37c;
    char p380[0x3f0 - 0x380];
    S32 f3f0;
    char p3f4[0x4ec - 0x3f4];
    S32 type;
    F32 f4f0;
    char p4f4[4];
    Vec3f camLoc, camFocus;
    F32 camTime, f514;
    char p518[4];
    S32 path, active, f524, camera, f52c, f530, f534;
    U32 flags;
    S32 checkpointOnce;
    GP(void) masks;

    int Kind() const { return lbl_803A0E18[type].kind; }
    Flags& ObjFlags() { return *(Flags*)&p0[0x10]; }
    Flags& Collide() { return *(Flags*)&f37c; }
    void SetCollide(Flags f) { Collide() = f & (kLayer1FBFFFFF | kLayer00400000); }
};
extern "C" {
extern char gAttrReader[];              // level settings
extern char gDataPath[];              // world (points and instances)
extern char gEvents[];              // message hub
extern GP(Game) gWorld;
extern S32 lbl_8040509C[1];
int fn_801E2198(Trigger*);
void CSimple_UpdateCollisionMask(Trigger*);
void fn_801E1DFC(void*);
void AttribReader_BeginSection(void*, const char*);
char* Attr_ReadString(void*, const char*, const char*);    // setting string
int Attr_ReadInt(void*, const char*, const char*);      // setting int
float Attr_ReadFloat(void*, const char*, const char*);    // setting float
int strlen(const char*);                // strlen
int strcasecmp(const char*, const char*);   // strcmp
int strcmp(const char*, const char*);   // stricmp
S32* GetPathMgr(void);
int PathManager__FindPath(void*, char*, int);
Vec3f* NamedPoint__FindByName(char*, const char*, int);
Instance* fn_801CBA50(char*, const char*, int, int);
void CEventDispatcher_Register(char*, void*, int);
void fn_80252418(Trigger*);
void* MemAlloc(int, int);
void* memset(void*, int, unsigned);
int fn_800AA4D4(Trigger*);
int fn_80207D58(Trigger*, int, int);
}
#define SETTING(key) Attr_ReadString(gAttrReader, key, key)
// string option `key`: sets the flag when it equals `value`, clears it for any other text (CLEAR_IF: the reverse)
#define SET_IF(key, value, mask) { char* s = SETTING(key); if (s) { if (strcasecmp(value, s) == 0) o->flags |= mask; else o->flags &= ~mask; } }
#define CLEAR_IF(key, value, mask) { char* s = SETTING(key); if (s) { if (strcasecmp(value, s) == 0) o->flags &= ~mask; else o->flags |= mask; } }
// position of the named point or instance; the trigger camera is dropped when it does not exist
#define READ_POS(typeKey, nameKey, pos) { \
    char* kind = SETTING(typeKey); \
    char* name = SETTING(nameKey); \
    if (kind && *kind && name && *name) { \
        if (strcasecmp(kind, "point") == 0) { \
            Vec3f* v = NamedPoint__FindByName(gDataPath, name, 0); \
            if (v) pos = *v; \
            else o->camera = 0; \
        } else if (strcasecmp(kind, "instance") == 0) { \
            Instance* n = fn_801CBA50(gDataPath, name, 0, 0); \
            if (n) pos = n->mtx.Pos(); \
            else o->camera = 0; \
        } \
    } else \
        o->camera = 0; \
    }

// Trigger zone setup from its "trigger_info" settings. The type picks a row of lbl_803A0E18 (kind and default flags),
// options per kind adjust the flags, the camera position and focus are looked up, the spline path and the mask list
// are created. Returns 0 when the base setup fails.
extern "C" int fn_800A99D8(Trigger* o)
{
    if (!fn_801E2198(o)) return 0;
    o->ObjFlags() |= lbl_80405C00;
    o->active = 1;
    CSimple_UpdateCollisionMask(o);
    o->f524 = 0;
    o->f52c = 0;
    o->f3f0 = 3;
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "trigger_info");
    o->type = -1;
    char* type = Attr_ReadString(gAttrReader, "trigger_type", "type");
    if (type) {
        for (int i = 0; strlen(lbl_803A0E18[i].name); i++) {
            if (strcasecmp(type, lbl_803A0E18[i].name) == 0) {
                o->type = i;
                break;
            }
        }
    }
    o->flags = lbl_803A0E18[o->type].flags;
    if (gWorld->world->players > 1 && (o->flags & 0x40000)) o->flags |= 0x20000;
    if (gWorld->world->level == 6 && strcmp(lbl_803A0E18[o->type].name, "pressure plate") == 0)
        o->flags |= 0x80000;
    int hidden = Attr_ReadInt(gAttrReader, "trigger_hidden", "hidden");
    if (hidden != 0x7fffffff && hidden) ((Hideable*)o)->Hide(1);
    char* path = SETTING("spline_path");
    o->path = 0;
    if (path) {
        o->path = PathManager__FindPath(GetPathMgr(), path, -1);
        if (!o->path) o->path = *GetPathMgr();
    }
    CLEAR_IF("TRIGGER_ONLY_ONCE", "false", 1)
    if (o->Kind() == 1) CLEAR_IF("Disable_Env_Actors", "true", 0x100)
    if (o->Kind() == 0) {
        CLEAR_IF("ALLOW_TRIGGER_AVATAR", "false", 0x80)
        CLEAR_IF("ALLOW_ENV_AVATAR", "false", 0x100)
        CLEAR_IF("SET_TRIGGER_DISABLED", "false", 0x400)
    }
    if (o->Kind() == 3) {
        SET_IF("ALLOW_TRIGGER_AVATAR", "true", 0x80)
        SET_IF("ALLOW_ENV_AVATAR", "true", 0x100)
        SET_IF("TRIGGER_VOLUMETRIC", "true", 0x40)
        SET_IF("TRIGGER_STEPPED_ON", "true", 4)
        SET_IF("TRIGGER_ONCE", "true", 1)
    }
    if (o->Kind() == 2) {
        char* s = SETTING("Checkpoint_Trigger_Once");
        if (s && strcasecmp("true", s) == 0) o->checkpointOnce = 1;
    }
    char* camera = SETTING("trigger_camera");
    if (camera && strcmp(camera, "True") == 0) {
        o->camera = 1;
        READ_POS("trigger_camera_loc", "trigger_camera_loc_name", o->camLoc)
        READ_POS("trigger_camera_focus", "trigger_camera_focus_name", o->camFocus)
        o->camTime = Attr_ReadFloat(gAttrReader, "trigger_camera_time", "trigger_camera_time");
        if (o->camTime == 3.39e38f) o->camTime = 5.0f;
    } else {
        o->camera = 0;
    }
    if (o->flags & 2) o->ObjFlags() |= lbl_80405BD8;
    if (o->flags & 0x800) CEventDispatcher_Register(gEvents, o->handle, 0x20000);
    if (o->flags & 0x40) {
        fn_80252418(o);
        if (o->flags & 0x20000) {
            o->masks = MemAlloc(0x44, 8);
            memset(o->masks, 0, 0x44);
        }
    }
    if (fn_800AA4D4(o) != -1) fn_80207D58(o, lbl_8040509C[fn_800AA4D4(o)], 0);
    Flags f = kLayer00400000;
    if (!(o->flags & 0x8000)) {
        if (o->flags & 0x80) f |= lbl_80405BD4;
        if (o->flags & 0x100) f |= lbl_80405BDC;
        if (o->flags & 0x4000) f |= lbl_80405BF8;
    }
    o->SetCollide(f);
    int off = 0;
    CSimple_UpdateCollisionMask(o);
    o->f534 = off;
    if (o->flags & 0x400) {
        o->active = 0;
        CSimple_UpdateCollisionMask(o);
    }
    if (o->flags & 4) o->ObjFlags() &= ~lbl_80405C00;
    o->f4f0 = 0.0f;
    o->f514 = 0.0f;
    return 1;
}
