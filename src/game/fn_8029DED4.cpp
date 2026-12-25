#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy
struct M4 {
    F32 m[4][4];
    M4() {}
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        Mtx44_Copy(this, &t);
    }
};
struct Mesh;
struct Lods { GP(Mesh) mesh[4]; };
struct Pose;
struct Draw {
    U8 b0, state;
    U16 flags;
    GP(void) mats[2];                    // +0x04
    GP(Pose) pose;                       // +0x0c
    M4 mtx;                              // +0x10
    Vec3f center;                        // +0x50
    char pad5c[0x78 - 0x5c];
    GP(Mesh) mesh;                       // +0x78 mesh, or a list of meshes with flag 4
};
struct Light { U32 flags; Vec3f dir; };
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
    S32 on;                              // +0x8c
};
struct Shadows { char pad[0x2c]; S32 drawing; S32 drawn; };
struct RenderMode { S32 x0; U16 fbWidth, efbHeight; };
struct Gfx { char pad[0x50]; GP(RenderMode) mode; };
extern "C" {
extern GP(Draw) lbl_804057E4;            // object being drawn
extern Vec3f lbl_803D6148;               // up vector
extern M4 lbl_803D5FB8;                  // view matrix of the light
extern M4 lbl_803D6038;                  // object to light
extern Gfx gScreenWidth;
extern char lbl_80405834[8];             // clear colour
extern Shadows lbl_803D6D1C;
void fn_8020C6D4(const Vec3f*, const Vec3f*, const Vec3f*, M4*);  // out a1=3
void fn_802BA2C4(int);
void MatrixStack__Load(M4*);
void TextureMgr__BindRenderTarget(int, int, int);
void TextureMgr__GetRenderTargetBinds(int, int, U16*, U16*, U16*, U16*);  // out a4=1 a5=1
void fn_802B39F8(int, void*, F32*);  // in a3=4
void fn_802BA0AC(int, int, int, int);
void RenderState__Change(int, int);
int fn_802B410C(Mesh*, M4*, void*, Pose*);
void TexBind__CopyFramebuffer(int);
}
// Renders the object into the shadow texture of each of its lights.
extern "C" void fn_8029DED4(Shadow* s)
{
    if (!s->count || !s->on || (s->draw->flags & 1)) return;
    lbl_804057E4 = s->draw;
    lbl_803D6D1C.drawing = 1;
    int lod = 0;
    Mesh* mesh;
    if (s->draw->flags & 4) mesh = ((Lods*)(Mesh*)s->draw->mesh)->mesh[lod];
    else mesh = s->draw->mesh;
    for (int i = 0; i < s->count; i++) {
        Light* light = s->light[i];
        Vec3f eye;
        eye = s->draw->center + s->dir[i];
        fn_8020C6D4(&eye, &s->draw->center, &lbl_803D6148, &lbl_803D5FB8);
        s->mtx[i]->mtx = lbl_803D5FB8;
        lbl_803D6038.Mul(s->draw->mtx, lbl_803D5FB8);
        fn_802BA2C4(0);
        MatrixStack__Load(&s->proj[i]->mtx);
        TextureMgr__BindRenderTarget(0, s->tex[i], 1);
        U16 w, h;
        TextureMgr__GetRenderTargetBinds(0, s->tex[i], 0, &w, &h, 0);
        F32 rect[4];
        rect[0] = 0.0f;
        rect[1] = 0.0f;
        rect[2] = (float)w / (float)gScreenWidth.mode->fbWidth;
        rect[3] = (float)h / (float)gScreenWidth.mode->efbHeight;
        fn_802B39F8(1, lbl_80405834, rect);
        fn_802BA0AC(1, 1, w - 2, h - 2);
        RenderState__Change(1, (lbl_804057E4->flags & 2) == 0);
        // 802B410C sets no result and 802C03B8 reads no argument; the nesting is only inferred from register allocation.
        TexBind__CopyFramebuffer(fn_802B410C(mesh, &s->draw->mtx, s->draw->mats[lod], s->draw->pose));
    }
    lbl_803D6D1C.drawn = 1;
    lbl_803D6D1C.drawing = 0;
}
