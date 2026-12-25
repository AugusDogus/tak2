// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=0 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=0,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=1,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=2 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=2,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=3 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=3,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=0,fn_80190C20=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=0,fn_80190C20=0,fn_80190D44=0 PPC_SEEDSTUB=1 PPC_FEWVALS=3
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
extern Flags lbl_80405C00, lbl_80405BD8, lbl_80405BE4, lbl_80405BD4, lbl_80405BDC, lbl_80405BF8, lbl_80405BF0;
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
    void SetCollide(Flags f) { Collide() = f & (lbl_80405BF0 | lbl_80405BE4); }
};
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern char lbl_803D53E4[];              // world (points and instances)
extern char lbl_803D5340[];              // message hub
extern GP(Game) lbl_80404F64;
extern S32 lbl_8040509C[1];
int fn_801E2198(Trigger*);
int fn_8020B34C(Trigger*);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);
char* fn_801E1E58(void*, const char*, const char*);    // setting string
int fn_801E1E04(void*, const char*, const char*);      // setting int
float fn_801E1E30(void*, const char*, const char*);    // setting float
int fn_80190E70(const char*);                // strlen
int fn_80190C20(const char*, const char*);   // strcmp
int fn_80190D44(const char*, const char*);   // stricmp
S32* fn_8026C034(void);
int fn_8026C3A4(void*, char*, int);
Vec3f* fn_801CC020(char*, const char*, int);
Instance* fn_801CBA50(char*, const char*, int, int);
void fn_801CA53C(char*, void*, int);
void fn_80252418(Trigger*);
void* fn_801BA0CC(int, int);
void* memset(void*, int, unsigned);
int fn_800AA4D4(Trigger*);
void fn_80207D58(Trigger*, int, int);
}
#define SETTING(key) fn_801E1E58(lbl_803D55F4, key, key)
// string option `key`: sets the flag when it equals `value`, clears it for any other text (CLEAR_IF: the reverse)
#define SET_IF(key, value, mask) { char* s = SETTING(key); if (s) { if (fn_80190C20(value, s) == 0) o->flags |= mask; else o->flags &= ~mask; } }
#define CLEAR_IF(key, value, mask) { char* s = SETTING(key); if (s) { if (fn_80190C20(value, s) == 0) o->flags &= ~mask; else o->flags |= mask; } }
// position of the named point or instance; the trigger camera is dropped when it does not exist
#define READ_POS(typeKey, nameKey, pos) { \
    char* kind = SETTING(typeKey); \
    char* name = SETTING(nameKey); \
    if (kind && *kind && name && *name) { \
        if (fn_80190C20(kind, "point") == 0) { \
            Vec3f* v = fn_801CC020(lbl_803D53E4, name, 0); \
            if (v) pos = *v; \
            else o->camera = 0; \
        } else if (fn_80190C20(kind, "instance") == 0) { \
            Instance* n = fn_801CBA50(lbl_803D53E4, name, 0, 0); \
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
    fn_8020B34C(o);
    o->f524 = 0;
    o->f52c = 0;
    o->f3f0 = 3;
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, "trigger_info");
    o->type = -1;
    char* type = fn_801E1E58(lbl_803D55F4, "trigger_type", "type");
    if (type) {
        for (int i = 0; fn_80190E70(lbl_803A0E18[i].name); i++) {
            if (fn_80190C20(type, lbl_803A0E18[i].name) == 0) {
                o->type = i;
                break;
            }
        }
    }
    o->flags = lbl_803A0E18[o->type].flags;
    if (lbl_80404F64->world->players > 1 && (o->flags & 0x40000)) o->flags |= 0x20000;
    if (lbl_80404F64->world->level == 6 && fn_80190D44(lbl_803A0E18[o->type].name, "pressure plate") == 0)
        o->flags |= 0x80000;
    int hidden = fn_801E1E04(lbl_803D55F4, "trigger_hidden", "hidden");
    if (hidden != 0x7fffffff && hidden) ((Hideable*)o)->Hide(1);
    char* path = SETTING("spline_path");
    o->path = 0;
    if (path) {
        o->path = fn_8026C3A4(fn_8026C034(), path, -1);
        if (!o->path) o->path = *fn_8026C034();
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
        if (s && fn_80190C20("true", s) == 0) o->checkpointOnce = 1;
    }
    char* camera = SETTING("trigger_camera");
    if (camera && fn_80190D44(camera, "True") == 0) {
        o->camera = 1;
        READ_POS("trigger_camera_loc", "trigger_camera_loc_name", o->camLoc)
        READ_POS("trigger_camera_focus", "trigger_camera_focus_name", o->camFocus)
        o->camTime = fn_801E1E30(lbl_803D55F4, "trigger_camera_time", "trigger_camera_time");
        if (o->camTime == 3.39e38f) o->camTime = 5.0f;
    } else {
        o->camera = 0;
    }
    if (o->flags & 2) o->ObjFlags() |= lbl_80405BD8;
    if (o->flags & 0x800) fn_801CA53C(lbl_803D5340, o->handle, 0x20000);
    if (o->flags & 0x40) {
        fn_80252418(o);
        if (o->flags & 0x20000) {
            o->masks = fn_801BA0CC(0x44, 8);
            memset(o->masks, 0, 0x44);
        }
    }
    if (fn_800AA4D4(o) != -1) fn_80207D58(o, lbl_8040509C[fn_800AA4D4(o)], 0);
    Flags f = lbl_80405BE4;
    if (!(o->flags & 0x8000)) {
        if (o->flags & 0x80) f |= lbl_80405BD4;
        if (o->flags & 0x100) f |= lbl_80405BDC;
        if (o->flags & 0x4000) f |= lbl_80405BF8;
    }
    o->SetCollide(f);
    int off = 0;
    fn_8020B34C(o);
    o->f534 = off;
    if (o->flags & 0x400) {
        o->active = 0;
        fn_8020B34C(o);
    }
    if (o->flags & 4) o->ObjFlags() &= ~lbl_80405C00;
    o->f4f0 = 0.0f;
    o->f514 = 0.0f;
    return 1;
}
