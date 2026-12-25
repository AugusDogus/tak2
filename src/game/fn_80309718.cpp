// ppcdiff-run: PPC_ARGS=a4=3,a5=2,a6=1
// ppcdiff-run: PPC_ARGS=a4=3,a5=2,a6=0
// ppcdiff-run: PPC_ARGS=a4=3,a5=2,a6=1,f4=0.0,f5=0.0,f6=0.0
// ppcdiff-run: PPC_ARGS=a4=0,a5=2,a6=1
#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[16];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Node { U8 b0, flags; U16 kind; char p4[0xc]; Mtx44 mtx; };
struct Format { char p[0x1c]; };                 // vertex format
struct Buffer { char p[4]; };                    // vertex buffer
struct Element { S32 kind; S32 rest[7]; };             // description of a vertex element
struct Ctl;
struct Effect;
extern "C" {
extern char lbl_8038B4E0[], lbl_8038B8D0[];     // vtables (named effect, this class)
extern const F32 lbl_80406F6C;                  // 2 pi
Node* fn_801BA0CC(int, int);                    // aligned allocation
char* fn_80191044(char*, const char*, int);     // strncpy
int fn_801BD8DC(Effect*, Node*, Node*, int);
void fn_80307C8C(Node*);
int fn_8029AEA0(Node*, int, int);
Format* fn_802BD850(Format*);                   // constructor
Buffer* fn_802C0BCC(Buffer*);                   // constructor
int fn_802BD944(Format*, int);
int fn_802C0C28(Buffer*, int, int, Element*);
void fn_802BDD68(Format*, Buffer*);
int fn_8030B5BC(Effect*);
float fn_8020CA60();                            // random number 0..1
void* memset(void*, int, unsigned);
}
static inline Vec3f operator+(const Vec3f& v, float k) { return Vec3f(v.x + k, v.y + k, v.z + k); }
static inline Vec3f operator-(const Vec3f& v, float k) { return Vec3f(v.x - k, v.y - k, v.z - k); }
struct Effect {
    GP(char) vt;
    Vec3f center;            // +4
    F32 radius;              // +0x10
    Vec3f lo, hi;            // +0x14, +0x20
    char name[0x14];         // +0x2c
    GP(Node) node;           // +0x40
    GP(Node) block;          // +0x44
    Vec3f pos, vel;          // +0x48, +0x54
    F32 spreadX, spreadY, spreadZ;   // +0x60
    char p6c[8];
    F32 f74, f78, f7c;
    S32 n80, n84;            // +0x80
    F32 f88, f8c, f90;
    GP(Ctl) ctl;             // +0x94
    F32 f98;
    S32 spin;                // +0x9c
    S32 straight;            // +0xa0
    GP(F32) angles;          // +0xa4
    GP(Format) format;       // +0xa8
    GP(Buffer) buffer;       // +0xac
    S32 count;               // +0xb0
    S32 fb4;
    Vec4f c0, c1, c2;        // +0xb8, +0xc8, +0xd8
    F32 a0, a1, a2;          // +0xe8
    F32 ff4, s1, s2, s4, s5; // +0xf4
    S32 s3;                  // +0x108

    // The inlined constructor of the named effect base.
    void InitNamed(const char* s)
    {
        vt = lbl_8038B4E0;
        node = fn_801BA0CC(0xb0, 8);
        block = fn_801BA0CC(0x40, 8);
        Vec3f& low = lo;
        int end = 0;
        fn_80191044(name, s, 0x13);
        name[0x13] = end;
        center.Set(0.0f, 0.0f, 0.0f);
        radius = 100000.0f;
        low = center - radius;
        hi = center + radius;
        fn_801BD8DC(this, node, block, 1);
        node->kind |= 0x1408;
        node->flags |= 1;
        node->mtx.SetIdentity();
        fn_80307C8C(node);
        fn_8029AEA0(node, 0, 0);
    }
};
// Constructor of the world space distortion particle emitter; returns it.
extern "C" Effect* fn_80309718(Effect* p, Vec3f* pos, Vec3f* vel, int n80, int n84, float f88, float f8c, float f90,
                               float sx, float sy, float sz, float f98, int spin, float ff4, Ctl* ctl, Vec4f* c0,
                               Vec4f* c1, Vec4f* c2, float s1, float s2, int s3, float s4, float s5)
{
    p->InitNamed("WorldSpaceDistortion");
    p->vt = lbl_8038B8D0;
    p->pos = *pos;
    p->vel = *vel;
    p->spreadX = sx;
    p->spreadY = sy;
    p->spreadZ = sz;
    p->n80 = n80;
    p->n84 = n84;
    p->f88 = f88;
    p->f8c = f8c;
    p->f90 = f90;
    p->ctl = ctl;
    p->f98 = f98;
    p->spin = spin;
    p->c0 = *c0;
    p->c1 = *c1;
    p->c2 = *c2;
    p->ff4 = ff4;
    p->s1 = s1;
    p->s2 = s2;
    p->s4 = s4;
    p->s5 = s5;
    p->s3 = s3;
    p->a0 = c0->w;
    p->a1 = c1->w;
    p->a2 = c2->w;
    if (p->spreadX == 0.0f && p->spreadY == 0.0f && p->spreadZ == 0.0f) p->straight = 1;
    else p->straight = 0;
    p->f7c = 1.0f;
    p->f74 = 0.0f;
    p->f78 = 0.0f;
    p->count = p->n80 * (p->n84 + 1);
    p->format = fn_802BD850(PORT_NEW(Format));
    fn_802BD944(p->format, 0);
    PORT_TEMP0(Element, e);
    memset(&e, 0, sizeof(e));
    e.kind = 2;
    p->buffer = fn_802C0BCC(PORT_NEW(Buffer));
    fn_802C0C28(p->buffer, p->count, 9, &e);
    fn_802BDD68(p->format, p->buffer);
    if (p->spin) {
        p->angles = PORT_NEW_ARR(F32, p->count);
        for (int i = 0; i < p->count; i++) p->angles[i] = fn_8020CA60() * lbl_80406F6C;
    } else {
        p->angles = 0;
    }
    fn_8030B5BC(p);
    return p;
}
