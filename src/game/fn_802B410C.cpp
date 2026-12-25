#include "port/types.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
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
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
};
struct M33 {
    F32 m[3][3];
    M33() {}
    // rotation part of a 4x4
    M33(const M4& a)
    {
        m[0][0] = a.m[0][0]; m[0][1] = a.m[0][1]; m[0][2] = a.m[0][2];
        m[1][0] = a.m[1][0]; m[1][1] = a.m[1][1]; m[1][2] = a.m[1][2];
        m[2][0] = a.m[2][0]; m[2][1] = a.m[2][1]; m[2][2] = a.m[2][2];
    }
};
// rotation * affine
static inline M4 operator*(const M33& a, const M4& b)
{
    PORT_TEMP0(M4, t);
    t.m[0][0] = a.m[0][0] * b.m[0][0] + a.m[0][1] * b.m[1][0] + a.m[0][2] * b.m[2][0];
    t.m[0][1] = a.m[0][0] * b.m[0][1] + a.m[0][1] * b.m[1][1] + a.m[0][2] * b.m[2][1];
    t.m[0][2] = a.m[0][0] * b.m[0][2] + a.m[0][1] * b.m[1][2] + a.m[0][2] * b.m[2][2];
    t.m[0][3] = 0.0f;
    t.m[1][0] = a.m[1][0] * b.m[0][0] + a.m[1][1] * b.m[1][0] + a.m[1][2] * b.m[2][0];
    t.m[1][1] = a.m[1][0] * b.m[0][1] + a.m[1][1] * b.m[1][1] + a.m[1][2] * b.m[2][1];
    t.m[1][2] = a.m[1][0] * b.m[0][2] + a.m[1][1] * b.m[1][2] + a.m[1][2] * b.m[2][2];
    t.m[1][3] = 0.0f;
    t.m[2][0] = a.m[2][0] * b.m[0][0] + a.m[2][1] * b.m[1][0] + a.m[2][2] * b.m[2][0];
    t.m[2][1] = a.m[2][0] * b.m[0][1] + a.m[2][1] * b.m[1][1] + a.m[2][2] * b.m[2][1];
    t.m[2][2] = a.m[2][0] * b.m[0][2] + a.m[2][1] * b.m[1][2] + a.m[2][2] * b.m[2][2];
    t.m[2][3] = 0.0f;
    t.m[3][0] = b.m[3][0];
    t.m[3][1] = b.m[3][1];
    t.m[3][2] = b.m[3][2];
    t.m[3][3] = 1.0f;
    return t;
}
struct M34 { F32 m[3][4]; };              // GX matrix
struct N33 { F32 m[3][3]; };              // GX normal matrix
extern "C" {
void* MemAlloc(unsigned, int);
void MemDebugStub(void*);
}
// Per-frame scratch memory
struct Block {
    GP(Block) next;
    GP(Block) prev;
    GP(char) data;
    U32 size;
    U32 used;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Block(unsigned n)
    {
        data = (char*)MemAlloc(n, 0x20);
        MemDebugStub(data);
        size = n;
        used = 0;
    }
    char* Alloc(unsigned n)
    {
        if (size - used >= n) {
            char* p = data + used;
            used += n;
            return p;
        }
        return 0;
    }
};
struct BlockList {
    GP(Block) head;
    GP(Block) tail;
    S32 pad;
    S32 count;
    void AddHead(Block* c)
    {
        if (!head) {
            tail = c;
            head = c;
            c->next = 0;
            c->prev = 0;
        } else {
            c->next = head;
            c->prev = 0;
            head->prev = c;
            head = c;
        }
        count++;
    }
    void AddTail(Block* c)
    {
        if (!head) {
            tail = c;
            head = c;
            c->next = 0;
            c->prev = 0;
        } else {
            c->next = 0;
            c->prev = tail;
            tail->next = c;
            tail = c;
        }
        count++;
    }
};
struct FrameHeap {
    BlockList l;
    char* Alloc(unsigned n)
    {
        n = (n + 0x1f) & ~0x1f;
        Block* b = l.head;
        char* p = 0;
        if (n > 0x8000) {
            b = new Block(n);
            MemDebugStub(b);
            p = b->Alloc(n);
            l.AddTail(b);
        }
        while (b && !p) {
            p = b->Alloc(n);
            if (!p) b = b->next;
        }
        if (!p) {
            b = new Block(0x8000);
            MemDebugStub(b);
            p = b->Alloc(n);
            l.AddHead(b);
        }
        return p;
    }
};
struct Stats {
    char pad[0x35c];
    S32 tris, stripTris, listTris, verts, drawn;
    char pad370[0x34];
    S32 bones;
};
struct Mgr { char pad[0x3c]; GP(Stats) stats; };
struct Pass { char pad[0x28]; S32 active; };  // shadow pass
struct World { U8 b0, state; U16 flags; };
struct TevState { char dl[0xb14]; S32 dlSize; };
struct Render {
    char pad[0x10];
    GP(TevState) cur;
    char pad14[0xc];
    S32 locked;
    void Load(TevState* t);
};
struct Layer { U16 id; U8 b2, tevMode, wrapS, wrapT, filter, flags; char pad[0x20]; };
struct Material { S32 x0; U8 count, pad5; Layer l[1]; };
struct Batch {
    GP(Batch) next;
    GP(Material) mat;
    char pad8[4];
    GP(TevState) tev;
    S32 size;
    char pad14[2];
    U16 tris;
    U8 pad18, flags;
    char pad1a[6];
    char dl[1];
};
struct Mesh {
    U8 b0, state;
    U16 flags;
    char pad4[0x50];
    GP(void) pos;
    char pad58[0x1c];
    S32 verts;
    GP(Batch) batches;
    char pad7c[0xc];
    GP(void) normals;
    char pad8c[4];
    GP(void) uv;
    char pad94[4];
    S32 numColors;
    GP(GP(void)) colors;
};
struct Bone { M4 mtx; char pad40[0xa0]; };
struct Pose { U16 count; char pad2[0xe]; GP(Bone) bones; };
extern "C" {
extern M4 lbl_803D5FB8;                   // view matrix
extern M4 lbl_803DA5E4;                   // current model-view matrix
extern M4 lbl_803DA554;                   // view to environment map
extern Pass lbl_803D6D1C;
extern S32 lbl_803D6BE4[];                // lighting enabled
extern S32 lbl_804058B8;                  // default material colour
extern GP(World) lbl_804057E4;
extern GP(Render) gGfxContext;
extern GP(FrameHeap) lbl_8040586C;
extern Mgr lbl_803D6A08;
void Profiler_Start(int);
void Profiler_Stop(int);
void fn_802B557C(Mesh*, M4*);
int fn_802B1C34(int);
int fn_802B1D60(int);
void Gfx__SetMaterialChannel(Render*, int, S32*);
void fn_802BA2C4(int);
void MatrixStack__Load(M4*);
void fn_802BA2E4(M4*, M34*);
void PSMTXInvXpose(M34*, M34*);
void DCFlushRange(void*, unsigned);
void DCFlushRangeNoSync(void*, unsigned);
void GXSetArray(int, void*, int);
void GXFlush(void);
void RenderState__Change(int, int);
void fn_802BFDA8(int, int, int, int);
void fn_802BFEB4(int, int, int);
int fn_802C00C0(int, int, int);
void GXCallDisplayList(void*, int);
}
inline void Render::Load(TevState* t)
{
    if (!locked && cur != t) {
        GXCallDisplayList(t, t->dlSize);
        cur = t;
    }
}
static inline int Lighting()
{
    if (fn_802B1C34(0x17) == 0 && fn_802B1D60(0x17) != 0) return 0;
    return lbl_803D6BE4[0];
}
// Draw the batches of a (skinned) model: concatenates the model matrix with the view, uploads the bone / normal matrices into
// scratch buffers and the vertex streams to the GX ids 9..0x17, then walks the batch list setting up each draw.
extern "C" void fn_802B410C(Mesh* o, M4* mtx, void* colors, Pose* pose)
{
    int flags = o->flags;
    int shadow = lbl_803D6D1C.active;
    int mode = 0;
    lbl_803DA5E4 = *mtx * lbl_803D5FB8;
    if (shadow) {
        if (flags & 0x40) return;
        if (flags & 0x4000) fn_802B557C(o, &lbl_803DA5E4);
        return;
    }
    Profiler_Start(3);
    if ((flags & 0x100) && !(lbl_804057E4->flags & 0x80)) {
        if (Lighting()) mode |= 2;
    }
    if (flags & 0x10) {
        if (!colors && o->numColors == 1) colors = o->colors[0];
        mode |= 1;
    }
    Gfx__SetMaterialChannel(gGfxContext, mode, &lbl_804058B8);
    if (flags & 0x40) {
        Bone* bone = pose->bones;
        M34* pos = (M34*)lbl_8040586C->Alloc(pose->count * sizeof(M34));
        N33* nrm = (N33*)lbl_8040586C->Alloc(pose->count * sizeof(N33));
        M34* env;
        if (flags & 0x2000) env = (M34*)lbl_8040586C->Alloc(pose->count * sizeof(M34));
        for (U16 i = 0; i < pose->count; i++) {
            PORT_TEMP0(M4, w);
            PORT_TEMP0(M34, inv);
            w.Mul(bone->mtx, lbl_803DA5E4);
            fn_802BA2E4(&w, &pos[i]);
            PSMTXInvXpose(&pos[i], &inv);
            for (int r = 0; r < 3; r++)
                for (int c = 0; c < 3; c++) nrm[i].m[r][c] = inv.m[r][c];
            if (flags & 0x2000) {
                M33 rot(w);
                PORT_TEMP0(M4, e);
                e = rot * lbl_803DA554;
                fn_802BA2E4(&e, &env[i]);
            }
            bone++;
        }
        DCFlushRangeNoSync(pos, pose->count * sizeof(M34));
        DCFlushRange(nrm, pose->count * sizeof(N33));
        GXSetArray(0x15, pos, sizeof(M34));
        GXSetArray(0x16, nrm, sizeof(N33));
        if (flags & 0x2000) {
            DCFlushRange(env, pose->count * sizeof(M34));
            GXSetArray(0x17, env, sizeof(M34));
        }
    } else {
        fn_802BA2C4(1);
        MatrixStack__Load(&lbl_803DA5E4);
        if (flags & 0x2000) {
            M33 rot(lbl_803DA5E4);
            PORT_TEMP0(M4, e);
            e = rot * lbl_803DA554;
            M34* env = (M34*)lbl_8040586C->Alloc(0x40);
            fn_802BA2E4(&e, env);
            DCFlushRange(env, sizeof(M34));
            GXSetArray(0x17, env, sizeof(M34));
        }
    }
    GXSetArray(9, o->pos, 0xc);
    GXSetArray(0xa, o->normals, 3);
    GXSetArray(0xd, o->uv, 8);
    GXSetArray(0xe, o->uv, 8);
    GXSetArray(0xf, o->uv, 8);
    GXSetArray(0x10, o->uv, 8);
    GXSetArray(0x11, o->uv, 8);
    GXSetArray(0x12, o->uv, 8);
    GXSetArray(0x13, o->uv, 8);
    GXSetArray(0x14, o->uv, 8);
    GXSetArray(0xb, colors, flags & 0x400 ? 4 : 2);
    GXFlush();
    int noFog = fn_802B1C34(6) == 0;
    for (Batch* b = o->batches; b; b = b->next) {
        Material* mat = b->mat;
        int fl = b->flags;
        int count = mat->count;
        Layer* l = mat->l;
        RenderState__Change(2, fl & 2 ? 2 : 1);
        RenderState__Change(3, l->tevMode);
        if (!noFog && (flags & 8)) RenderState__Change(6, !(fl & 0x40));
        RenderState__Change(0x13, l->flags & 0x40 ? 0x60 : 0);
        int unit = 0;
        for (int i = 0; i < count; i++, l++) {
            fn_802BFDA8(l->id, l->wrapS, l->wrapT, 0);
            fn_802BFEB4(l->id, l->filter, 0);
            unit = fn_802C00C0(l->id, unit, i);
        }
        gGfxContext->Load(b->tev);
        GXCallDisplayList(b->dl, b->size);
        if (lbl_803D6A08.stats) {
            lbl_803D6A08.stats->tris += b->tris;
            if (lbl_804057E4->state & 4)
                lbl_803D6A08.stats->stripTris += b->tris;
            else
                lbl_803D6A08.stats->listTris += b->tris;
        }
        if (lbl_803D6A08.stats)
            lbl_803D6A08.stats->drawn += b->tris;
    }
    if (lbl_803D6A08.stats)
        lbl_803D6A08.stats->verts += o->verts;
    if (pose && lbl_803D6A08.stats)
        lbl_803D6A08.stats->bones += pose->count;
    Profiler_Stop(3);
}
