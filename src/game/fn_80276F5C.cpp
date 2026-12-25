#include "math/vec.h"
struct M4 {
    F32 m[4][4];
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetScale(const Vec3f& s) { SetScale(s.x, s.y, s.z); }
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
};
struct M33 : Mtx33 {
    Vec3f Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); }
};
struct Extra { S32 f0; S32 slots[2]; S32 fc; S32 f10; S32 ref; S32 f18; };
struct Geo { char pad0[0x98]; U32 count; GP(S32) table; };
struct Inst {
    U32 flags;              // byte +1 is the second flag byte
    S32 mats[2];
    S32 fc;
    M4 mtx;                 // 0x10
    char pad50[0x28];
    S32 model;              // 0x78
    char pad7c[0x14];
    union { S32 anim; struct { S16 id; S16 sub; } a; } u;   // 0x90
    GP(Extra) extra;        // 0x94, offset in the file, pointer after the fix-up
    char pad98[2];
    U16 lit;                // 0x9a
    char pad9c[4];
    GP(char) lights;        // 0xa0
    U16& Bits() { return *(U16*)((char*)this + 2); }
};
extern "C" {
int dblGetItem(void*, int);
Geo* Database__GetReferencedObject(Inst*, int);
int fn_802B7EE4(void);
int fn_802B86B0(int, int, int, int);
int Database__FindObjectByType(void*, int, int, int, int, int, int, int);
void fn_802984A0(Inst*, U16);
int fn_8020F088(M4*, M33*, Vec3f*, F32*, F32*, F32*, F32*, F32*, F32*);
char* fn_802776E0(void*);
void* Heap_New(unsigned);
}
// Turns the file offsets and indices of an instance into pointers.
extern "C" void fn_80276F5C(Inst* o, void* tbl, void* models, void* lods)
{
    if (o->Bits() & 4)
        o->model = dblGetItem(lods, o->model);
    else
        o->model = dblGetItem(models, o->model);
    o->extra = (Extra*)((char*)o + PORT_F(S32, &o->extra, 0));
    if (o->extra->ref == -1)
        o->extra->ref = 0;
    else
        o->extra->ref = dblGetItem(tbl, o->extra->ref);
    int i;
    for (i = 0; i <= 1; i++) {
        if (o->mats[i] != -1) {
            Geo* g = Database__GetReferencedObject(o, i);
            if ((U32)o->mats[i] < g->count)
                o->mats[i] = g->table[o->mats[i]];
            else
                o->mats[i] = 0;
        } else
            o->mats[i] = 0;
    }
    if (o->u.a.id == -1 || !fn_802B7EE4())
        o->u.anim = 0;
    else
        o->u.anim = fn_802B86B0(fn_802B7EE4(), (U16)o->u.a.id, 0, o->u.a.sub);
    o->extra->f0 = 0;
    o->extra->f10 = 0;
    o->extra->f18 = 0;
    for (i = 0; i < 2; i++)
        o->extra->slots[i] = 0;
    int r = Database__FindObjectByType(Database__GetReferencedObject(o, 0), 0, 0, 0, 0, 0, 0, 0);
    if (r)
        fn_802984A0(o, r);
    if (o->flags & 0x8010) {
        M33 rot;
        Vec3f pos, scale;
        F32 sx, sy, sz, a, b, c;
        fn_8020F088(&o->mtx, &rot, &pos, &sx, &sy, &sz, &a, &b, &c);
        scale.Set(sx, sy, sz);
        Vec3f up;
        up = rot.Row(1);
        if (!(up.y < 0.99f)) {
            o->mtx.SetScale(scale);
            o->mtx.SetPos(pos);
        }
    }
    if (o->lit & 1)
        o->lights = fn_802776E0(Heap_New(0x54));
}
