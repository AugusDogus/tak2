// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=1
#include "port/types.h"
#include "math/vec.h"
struct Wave { F32 f0, f4; char name[0x20]; };
struct Stage {
    S32 id;
    char name[0x20];
    char target[0x20];
    S32 off, loop;
    F32 f4c, f50;
    char kind[0x20];
    Vec3f pos;
    F32 f80, f84, f88, f8c;
    Wave w90, wb8;
    F32 fe0, fe4;
    Stage() {}
};
struct Config {
    Vec3f pos;
    Vec3f rot;
    char path18[0x20], path38[0x20];
    S32 nx, nz;
    F32 w, h;
    S32 rgba68[4];
    S32 i78, i7c, i80, i84, i88, i8c;
    S32 rgba90[4];
    Vec3f up;
    S32 iac, ib0, ib4, ib8;
    F32 fbc, fc0;
    S32 ic4;
    F32 fc8, fcc;
    S32 id0;
    F32 fd4, fd8, fdc;
    Wave waves[3];
    char tex[0x80];
    Stage stages[6];
    S32 count;
};
struct Entry {
    S32 id;
    char on;
    char name[0x20];
    char target[0x20];
    char kind[0x20];
    F32 f68, f6c, f70, f74;
    char pad78[0xb0 - 0x78];
};
struct Template {
    S32 f0;
    F32 w, h;
    char padc[0x28 - 0xc];
    S32 i28, i2c;
    char pad30[8];
    char tex[0x64];
    Entry entries[5];
    S32 i40c;
    Vec3f pos;
    F32 angle;
};
struct Info { char p0[0x20]; char name[0x20]; };
struct Field { char p0[0x44]; S32 v44; char p48[0x8c - 0x48]; GP(char) body; char p90[0xcc - 0x90]; GP(Info) info; };
struct List { S32 count; };
extern "C" {
void fn_802DD8BC(List*, Config*);
Field* fn_802DDAD0(List*, Config*, int);
int fn_802DF080(List*, char*);
char* fn_80190DEC(char*, const char*);
char* strcpy(char*, const char*);
char* fn_80191044(char*, char*, int);
int fn_80191110(char*, const char*);
int fn_8029AEA0(char*, int, int);
float fn_8018D424(float);
float fn_8018D25C(float);
int fn_802DC9E8(List*, Field*);
extern float lbl_80406F8C;
}
static inline void SinCos(float a, float& s, float& c)
{
    s = fn_8018D424(a);
    c = fn_8018D25C(a);
}
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetRotY(float a)
    {
        float s, c; SinCos(a, s, c);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    Vec3f Rotate(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2]);
    }
};
extern "C" int fn_802DCB94(List* list, Template* t, char* name, int ix, int iz)
{
    Config c;
    fn_802DD8BC(list, &c);
    list->count = 0;
    Vec3f v((float)ix * t->w, 0.0f, (float)iz * t->h);
    Vec3f pos;
    M4 rot;
    rot.SetRotY(t->angle);
    v = rot.Rotate(v);
    pos = t->pos + v;
    c.pos.Set(pos.x, pos.y, pos.z);
    c.rot.Set(90.0f, t->angle * lbl_80406F8C, 0.0f);
    c.w = t->w;
    c.h = t->h;
    if (c.w < 10.0f && c.h < 10.0f) c.nz = c.nx = 2;
    else if (c.w < 20.0f && c.h < 20.0f) c.nz = c.nx = 10;
    else if (c.w > 200.0f && c.h > 200.0f) c.nz = c.nx = 30;
    else c.nz = c.nx = 15;
    c.i7c = 1;
    c.i88 = 1;
    c.i8c = 1;
    c.fd4 = 10.0f;
    c.fd8 = 20.0f;
    c.fc8 = 0.5f;
    c.fcc = 0.02f;
    c.i84 = t->i2c;
    c.ic4 = t->i28;
    list->count = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (fn_802DF080(list, t->entries[i].name) != -1) {
            c.stages[list->count].id = t->entries[i].id;
            fn_80190DEC(c.stages[list->count].target, t->entries[i].target);
            c.stages[list->count].f4c = t->entries[i].f68;
            c.stages[list->count].f50 = t->entries[i].f6c;
            c.stages[list->count].fe0 = t->entries[i].f70;
            c.stages[list->count].fe4 = t->entries[i].f74;
            fn_80190DEC(c.stages[list->count].name, t->entries[i].name);
            fn_80190DEC(c.stages[list->count].kind, t->entries[i].kind);
            list->count++;
        }
    }
    i = 0;
    int mode = fn_80191110(t->tex, "lava") == 0 ? 4 : 0;
    for (; i < 5 - list->count; i++) {
        c.stages[list->count + i].id = mode;
        strcpy(c.stages[list->count + i].target, "DEFAULT");
        c.stages[list->count + i].fe0 = 0.0f;
        c.stages[list->count + i].fe4 = 0.0f;
        c.stages[list->count + i].f4c = 1.0f;
        c.stages[list->count + i].f50 = 1.0f;
        strcpy(c.stages[list->count + i].name, "NONE");
        strcpy(c.stages[list->count + i].kind, "DECAL");
    }
    c.waves[0].f0 = 0.5f;
    c.waves[0].f4 = 0.5f;
    strcpy(c.waves[0].name, "NOISE");
    c.waves[1].f0 = 1.5f;
    c.waves[1].f4 = 0.2f;
    strcpy(c.waves[1].name, "NOISE");
    c.waves[2].f0 = 1.5f;
    c.waves[2].f4 = 0.2f;
    strcpy(c.waves[2].name, "NOISE");
    c.stages[0].w90.f0 = 1.0f;
    c.stages[0].w90.f4 = 0.02f;
    strcpy(c.stages[0].w90.name, "NOISE");
    c.stages[0].wb8.f0 = 0.5f;
    c.stages[0].wb8.f4 = 0.4f;
    strcpy(c.stages[0].wb8.name, "NONE");
    fn_80190DEC(c.tex, t->tex);
    c.count = list->count;
    Field* f = fn_802DDAD0(list, &c, 1);
    if (!f) return 0;
    f->v44 = list->count;
    fn_8029AEA0(f->body, 0, 0);
    fn_80191044(f->info->name, name, 0x20);
    return fn_802DC9E8(list, f);
}
