#include "port/types.h"
#include "math/vec.h"
struct M4 { F32 m[16]; };
struct Light { U32 flags; Vec3f dir; };
struct Draw { U8 b0, state; U16 flags; char pad4[0x5c - 4]; F32 radius; };
struct View { S32 x0; char frustum[1]; };
struct Mtx { char pad[0xc]; M4 mtx; };
struct Shadow {
    GP(Shadow) next;
    GP(Draw) draw;
    GP(Light) light[4];                  // +0x08
    S32 count;                           // +0x18
    GP(View) view[4];                    // +0x1c
    Vec3f dir[4];                        // +0x2c
    GP(Mtx) proj[4];                     // +0x5c
    GP(Mtx) mtx[4];                      // +0x6c
    S32 tex[4];                          // +0x7c
    S32 x8c;
    U32 id;                              // +0x90
    S32 x94;
};
extern "C" {
extern GP(Shadow) lbl_803D6D1C[];
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F88;                 // pi / 180
extern F32 lbl_80406F8C;                 // 180 / pi
int TextureMgr__AllocRenderTarget(int);
View* fn_8028BBA0(void);
Mtx* MatrixPool__Alloc(Shadow*);
void ShadowMgr__ReleaseLightSlot(Shadow*, int);
float atanf(float);                // atanf
float tanf(float);                // tanf
float atan2f(float, float);         // atan2f
void fn_802706B4(char*, float, float, int, float, float, float, float);
void fn_802BA2C4(int);
void MatrixStack__Push(void);
void MatrixStack__LoadIdentity(void);
void MatrixStack__Perspective(float, float, float, float);
M4* fn_802BA2CC(int);
void MatrixStack__Pop(void);
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float LenXZ(const Vec3f& v) { return sqrtf(v.x * v.x + v.z * v.z); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
// Adds a light to a projected shadow: allocates its texture, view volume and matrices and builds the projection.
extern "C" int fn_8029D664(unsigned id, Light* light, float size)
{
    if (!(light->flags & 4)) return 0;
    Shadow* s = &lbl_803D6D1C[0][id >> 16];
    if (s->id != id) return 0;
    for (int i = 0; i < s->count; i++)
        if (s->light[i] == light) return 1;
    if (s->count == 4) return 0;
    s->light[s->count] = light;
    s->tex[s->count] = 0;
    s->view[s->count] = 0;
    s->proj[s->count] = 0;
    s->mtx[s->count] = 0;
    s->tex[s->count] = TextureMgr__AllocRenderTarget(0);
    if (!s->tex[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    s->view[s->count] = fn_8028BBA0();
    if (!s->view[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    s->proj[s->count] = MatrixPool__Alloc(s);
    if (!s->proj[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    s->mtx[s->count] = MatrixPool__Alloc(s);
    if (!s->mtx[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    float r = s->draw->radius;
    float zNear = 25.0f - r;
    float zFar = 29.5f;
    float fov = atanf((r + r) * size * 0.04f) * lbl_80406F8C;
    fn_802706B4(s->view[s->count]->frustum, zNear, zFar, 0, 0.0f, 0.0f, fov, 1.0f);
    Vec3f d = light->dir;
    float len = LenXZ(d);
    float a = Atan2(Y(d), len);
    float lim = lbl_80406F88 * 60.0f;
    if (!(a >= lim)) SetY(d, len * tanf(lim));
    NormFast(d);
    s->dir[s->count] = d * 25.0f;
    fn_802BA2C4(0);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Perspective(fov, 1.0f, zNear, zFar);
    Mtx* m = s->proj[s->count];
    m->mtx = *fn_802BA2CC(0);
    MatrixStack__Pop();
    s->count++;
    return 1;
}
