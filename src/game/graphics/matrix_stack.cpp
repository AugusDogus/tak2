// The three matrix stacks (projection, model, texture): changes of the current matrix and its transfer to GX, viewports.
#define OWNS_802B96B4
#include "game/functions.h"
#include "game/gfx.h"

extern "C" {
void MatrixStack__MultMatrix(const Mtx44* m);
void MatrixStack__Upload();
void Gfx__SetViewport(unsigned x, unsigned y, unsigned w, unsigned h);
void Matrix__ToGXMtx(const Mtx44* m, F32 (*to)[4]);
void GXLoadPosMtxImm(F32 (*m)[4], int id);
void GXLoadNrmMtxImm(F32 (*m)[4], int id);
void GXLoadTexMtxImm(F32 (*m)[4], int id, int type);
extern S32 lbl_803A95CC[];               // GX texture matrix of each texture stage
}

// Values of the graphics library.
enum { GX_PERSPECTIVE = 0, GX_ORTHOGRAPHIC = 1 };
enum { GX_PNMTX0 = 0, GX_MTX3x4 = 0 };

static inline Mtx44* CurrentMatrix() { return lbl_803DAF58[lbl_804058D8].top; }

// Copies integers, an assignment of Mtx44 copies floats.
static inline void CopyWords(Mtx44* to, const Mtx44* from)
{
    struct Words { S32 w[16]; };
    *(Words*)to = *(const Words*)from;
}

static inline Mtx44 Product(const Mtx44& a, const Mtx44& b)
{
    Mtx44 r;
    r.MulFull(a, b);
    return r;
}

// The graphics library has column vectors, the game has row vectors.
static inline void Transpose(Mtx44& a)
{
    Mtx44 t;
    t.m[0][0] = a.m[0][0]; t.m[0][1] = a.m[1][0]; t.m[0][2] = a.m[2][0]; t.m[0][3] = a.m[3][0];
    t.m[1][0] = a.m[0][1]; t.m[1][1] = a.m[1][1]; t.m[1][2] = a.m[2][1]; t.m[1][3] = a.m[3][1];
    t.m[2][0] = a.m[0][2]; t.m[2][1] = a.m[1][2]; t.m[2][2] = a.m[2][2]; t.m[2][3] = a.m[3][2];
    t.m[3][0] = a.m[0][3]; t.m[3][1] = a.m[1][3]; t.m[3][2] = a.m[2][3]; t.m[3][3] = a.m[3][3];
    a = t;
}

// Leaves a singular matrix unchanged.
static inline void Invert(Mtx44& a)
{
    Mtx44 inverse;
    if (Matrix__Invert(a.m[0], inverse.m[0])) a = inverse;
}

static inline void SetProjectionType(int type)
{
    lbl_804060B8 = type;
    *lbl_803DAF58[lbl_804058D8].projectionType = type;
}

extern "C" void MatrixStack__LoadIdentity()
{
    CurrentMatrix()->SetIdentity();
    MatrixStack__Upload();
}

extern "C" void MatrixStack__Load(const Mtx44* m)
{
    CopyWords(CurrentMatrix(), m);
    MatrixStack__Upload();
}

// The current matrix becomes m * current.
extern "C" void MatrixStack__MultMatrix(const Mtx44* m)
{
    int stack = lbl_804058D8;
    *lbl_803DAF58[stack].top = Product(*m, *lbl_803DAF58[stack].top);
    MatrixStack__Upload();
}

extern "C" void MatrixStack__Scale(float x, float y, float z)
{
    Mtx44 m;
    m.SetIdentity();
    m.m[0][0] = x;
    m.m[1][1] = y;
    m.m[2][2] = z;
    MatrixStack__MultMatrix(&m);
}

extern "C" void MatrixStack__Translate(float x, float y, float z)
{
    Mtx44 m;
    m.SetIdentity();
    m.m[3][0] = x;
    m.m[3][1] = y;
    m.m[3][2] = z;
    MatrixStack__MultMatrix(&m);
}

// fov is the vertical angle in degrees.
extern "C" void MatrixStack__Perspective(float fov, float aspect, float nearZ, float farZ)
{
    if (nearZ == farZ) return;
    Mtx44 m;
    C_MTXPerspective(m.m[0], fov, aspect, nearZ, farZ);
    SetProjectionType(GX_PERSPECTIVE);
    Transpose(m);
    MatrixStack__MultMatrix(&m);
}

extern "C" void MatrixStack__Ortho(float left, float right, float bottom, float top, float nearZ, float farZ)
{
    Mtx44 m;
    C_MTXOrtho(&m, bottom, top, left, right, nearZ, farZ);
    SetProjectionType(GX_ORTHOGRAPHIC);
    Transpose(m);
    MatrixStack__MultMatrix(&m);
}

// Viewport and scissor from x, y, width and height as shares of the screen.
extern "C" void Gfx__SetViewportShares(const Vec4f* rect)
{
    float width = (float)gScreenWidth.width;
    float height = (float)gScreenWidth.height;
    GXSetViewport(rect->x * width, rect->y * height, rect->z * width, rect->w * height, 0.0f, 1.0f);
    GXSetScissor((unsigned)(rect->x * width), (unsigned)(rect->y * height), (unsigned)(rect->z * width), (unsigned)(rect->w * height));
}

// Viewport and scissor of the whole screen.
extern "C" void Gfx__SetFullViewport()
{
    Gfx__SetViewport(0, 0, gScreenWidth.width, gScreenWidth.height);
}

// Viewport and scissor in pixels. The arguments are unsigned: a negative position becomes a huge one.
extern "C" void Gfx__SetViewport(unsigned x, unsigned y, unsigned w, unsigned h)
{
    GXSetViewport((float)x, (float)y, (float)w, (float)h, 0.0f, 1.0f);
    GXSetScissor(x, y, w, h);
}

// Duplicates the current matrix.
extern "C" void MatrixStack__Push()
{
    Mtx44* top = CurrentMatrix();
    CopyWords(&top[1], &top[0]);
    int stack = lbl_804058D8;
    if (stack == kMatrixStack_Projection) {
        S32* type = lbl_803DAF58[stack].projectionType;
        lbl_803DAF58[stack].projectionType = type + 1;
        type[1] = lbl_804060B8;
    }
    lbl_803DAF58[lbl_804058D8].top++;
    lbl_803DAF58[lbl_804058D8].depth++;
}

extern "C" void MatrixStack__Pop()
{
    int stack = lbl_804058D8;
    lbl_803DAF58[stack].depth--;
    lbl_803DAF58[stack].top--;
    if (stack == kMatrixStack_Projection) {
        S32* type = lbl_803DAF58[stack].projectionType;
        lbl_803DAF58[stack].projectionType = type - 1;
        lbl_804060B8 = type[-1];
    }
    MatrixStack__Upload();
}

// Selects the matrix stack that the other functions change.
extern "C" void MatrixStack__Select(int stack) { lbl_804058D8 = stack; }

// The top of a matrix stack.
extern "C" Mtx44* MatrixStack__GetTop(int stack) { return lbl_803DAF58[stack].top; }

extern "C" void Matrix__ToGXMtxThunk(const Mtx44* m, F32 (*to)[4]) { Matrix__ToGXMtx(m, to); }

// Loads the current matrix into GX: as projection, as position and normal matrix, or as matrix of the current texture stage.
extern "C" void MatrixStack__Upload()
{
    F32 gx[3][4];
    Mtx44 m;
    int stack = lbl_804058D8;
    if (stack == kMatrixStack_Projection) {
        m = *lbl_803DAF58[stack].top;
        Transpose(m);
        GXSetProjection(m.m[0], lbl_804060B8);
    } else if (stack == kMatrixStack_Model) {
        m = *lbl_803DAF58[kMatrixStack_Model].top;
        Matrix__ToGXMtx(&m, gx);
        GXLoadPosMtxImm(gx, GX_PNMTX0);
        Invert(m);
        Transpose(m);
        Matrix__ToGXMtx(&m, gx);
        GXLoadNrmMtxImm(gx, GX_PNMTX0);
    } else if (stack == kMatrixStack_Texture) {
        Matrix__ToGXMtx(lbl_803DAF58[kMatrixStack_Texture].top, gx);
        GXLoadTexMtxImm(gx, lbl_803A95CC[TextureStageState__GetCurrentStage()], GX_MTX3x4);
    }
}

// Transposes the first three columns of m.
extern "C" void Matrix__ToGXMtx(const Mtx44* m, F32 (*to)[4])
{
    to[0][0] = m->m[0][0];
    to[0][1] = m->m[1][0];
    to[0][2] = m->m[2][0];
    to[0][3] = m->m[3][0];
    to[1][0] = m->m[0][1];
    to[1][1] = m->m[1][1];
    to[1][2] = m->m[2][1];
    to[1][3] = m->m[3][1];
    to[2][0] = m->m[0][2];
    to[2][1] = m->m[1][2];
    to[2][2] = m->m[2][2];
    to[2][3] = m->m[3][2];
}
