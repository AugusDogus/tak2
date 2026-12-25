#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; };
struct VertFmt { S32 v[8]; };
struct VertBuf {
    GP(VbDesc) d;
    void SetPos(int i, const Vec3f& p) { *(Vec3f*)(d->data + i * d->stride) = p; }
    void SetColor(int i, U32 c) { *(U32*)(d->data + (i * d->stride + d->colorOff)) = c; }
};
struct Mesh;
VertBuf* VbCtor(void*) asm("fn_802C0BCC");
Mesh* MeshCtor(void*) asm("ProcModel__Construct");
extern "C" {
void* memset(void*, int, unsigned);
extern S32 lbl_804060E8, lbl_804060EC, lbl_80406100, lbl_80406104, lbl_80406108, lbl_804060FC, lbl_804060F8;
extern F32 lbl_804060F4;
extern GP(Mesh) lbl_804060E0;
extern GP(VertBuf) lbl_804060E4;
extern GP(F32) lbl_804060F0;
extern Mtx44 lbl_803E74AC;
extern const F32 lbl_80406F6C;
int ProcModel__AllocateGeometry(Mesh*, int);
int VertexBufferRef__Create(VertBuf*, int, int, VertFmt*);
void fn_802BDD68(Mesh*, VertBuf*);
int fn_802BDA0C(Mesh*, U16*, unsigned);
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
float fn_8020CA60();
}
// Vertex index of the first column of a row of cells and of the row below it.
struct Rows { int top, bottom; };
// Water surface: w x h cells, one triangle strip per row.
extern "C" void fn_802F8128(int w, int h, int mode, float size) {
    lbl_804060E8 = w;
    lbl_804060EC = h;
    lbl_804060F4 = size;
    lbl_80406100 = mode;
    lbl_80406104 = 0;
    lbl_80406108 = 0;
    if (mode == 4) lbl_80406104 = 0x12;
    lbl_803E74AC.SetIdentity();
    lbl_804060E0 = MeshCtor(operator new(0x1c));
    ProcModel__AllocateGeometry(lbl_804060E0, 0);
    VertFmt fmt;
    memset(&fmt, 0, sizeof(fmt));
    fmt.v[0] = 2;
    lbl_804060E4 = VbCtor(operator new(4));
    VertexBufferRef__Create(lbl_804060E4, (lbl_804060E8 + 1) * (lbl_804060EC + 1), 9, &fmt);
    fn_802BDD68(lbl_804060E0, lbl_804060E4);
    U16* idx = new U16[(lbl_804060EC + 1) * 2];
    int i, j;
    Rows r;
    r.bottom = 0;
    for (i = 0; i < lbl_804060E8; i++) {
        r.top = r.bottom;
        r.bottom += lbl_804060EC + 1;
        for (j = 0; j < lbl_804060EC + 1; j++) {
            idx[j * 2] = r.top + j;
            idx[j * 2 + 1] = r.bottom + j;
        }
        fn_802BDA0C(lbl_804060E0, idx, (U16)((lbl_804060EC + 1) * 2));
    }
    if (idx) delete[] idx;
    fn_802C0C7C(lbl_804060E4);
    for (i = 0; i < lbl_804060E8 + 1; i++) {
        for (j = 0; j < lbl_804060EC + 1; j++) {
            Vec3f p((float)i / (float)lbl_804060E8, 1.0f - (float)j / (float)lbl_804060EC, 0.0f);
            int k = j + i * (lbl_804060EC + 1);
            lbl_804060E4->SetPos(k, p.Ref());
            lbl_804060E4->SetColor(k, 0xffffffff);
        }
    }
    lbl_804060F0 = new F32[(lbl_804060E8 + 1) * (lbl_804060EC + 1)];
    for (i = 0; i < lbl_804060E8 + 1; i++)
        for (j = 0; j < lbl_804060EC + 1; j++)
            lbl_804060F0[j + i * lbl_804060EC] = fn_8020CA60() * lbl_80406F6C;
    fn_802C0E3C(lbl_804060E4);
    lbl_804060FC = -1;
    lbl_804060F8 = 1;
}
