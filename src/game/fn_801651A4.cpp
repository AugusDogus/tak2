#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-sweep: args=a2 PPC_CMPVALS=1
#include "math/vec.h"
struct Clock { char p0[0x20]; F32 now; };
struct M33;
extern "C" int fn_8020CD84(M33*, M33*);   // inverse, 0 if singular
struct M33 {
    F32 m[9];
    M33() {}
    void Set(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
        m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; m[6] = g; m[7] = h; m[8] = i;
    }
    M33& operator=(const M33& o) {
        Set(o.m[0], o.m[1], o.m[2], o.m[3], o.m[4], o.m[5], o.m[6], o.m[7], o.m[8]);
        return *this;
    }
    void Invert() { M33 inv; if (fn_8020CD84(this, &inv)) *this = inv; }
};
static inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Body {
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    Vec3f vel;
    char p70[0x80 - 0x70];
    GP(char) model;
    char p84[0x194 - 0x84];
    char id[4];
};
struct Flea {
    GP(char) own;
    char p4[0x150 - 4];
    S32 state;
    GP(Body) body;
    char p158[0x164 - 0x158];
    GP(Body) target;
    Vec3f offset;
    F32 next;
    S32 f178;
    char p17c[0x1a0 - 0x17c];
    GP(char) effect;
    char p1a4[0x1e0 - 0x1a4];
    F32 turn;
};
extern "C" {
extern Clock lbl_803D525C;        // game state (+0x20 time)
extern F32 lbl_803D527C[];        // game time
extern char lbl_803D5340[];       // message dispatcher
extern char lbl_803E0370[];
extern GP(char) lbl_80404EDC;
extern F32 lbl_80406F88;          // degrees -> radians
void fn_801CA6EC(char*, int, int, char*, char*);
void fn_8005559C(char*, int, float, int);
void fn_802F3C6C(char*);
void fn_80164F00(Flea*);
Body* fn_802ABAD4(char*, int, const char*);
float fn_802ABB10(char*, int, const char*);
void fn_8020B4F8(Body*);
void fn_802057D4(Body*, float, float, float);
void fn_80205B5C(Body*, float, float, float);
}
static inline unsigned Id(int msg) { return (U16)msg; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void Send(Flea* p, int id) { fn_801CA6EC(lbl_803D5340, id, 0, p->own, p->body ? p->body->id : 0); }

// Messages for the owner-driven creature (p+0x150 state, p+0x154 owner, p+0x174 timer).
extern "C" void fn_801651A4(Flea* p, int msg) {
    switch (Id(msg)) {
    case 0xb3:
        p->state = 3;
        break;
    case 0xb5: {
        p->state = 0xd;
        Clock* g = &lbl_803D525C;
        p->next = g->now + 0.5f;
        p->body->vel *= 0.25f;
        Send(p, 0x200bb);
        if (p->effect != 0) {
            p->next = g->now + 0.25f;
            p->state = 0xe;
        }
        break;
    }
    case 0xb4:
        Zero(p->body->vel);
        p->turn = lbl_80406F88 * 20.0f;
        fn_8005559C(lbl_80404EDC + 0x516c, 0, 0.0f, 0);
        fn_802F3C6C(lbl_803E0370);
        if (p->effect != 0) {
            fn_80164F00(p);
            p->next = lbl_803D527C[0] + 1.0f;
            p->state = 0xb;
        } else {
            p->target = fn_802ABAD4(p->body->model, 3, "pBiteTarget");
            if (p->target != 0) {
                p->state = 6;
                fn_802F3C6C(lbl_803E0370);
                M33 m = p->target->rot;
                m.Invert();
                Vec3f d = p->body->pos - p->target->pos;
                p->offset = d * m;
            } else {
                p->state = 0xa;
                p->next = lbl_803D527C[0] + 1.0f;
                Zero(p->body->vel);
                Send(p, 0x200bc);
                fn_8020B4F8(p->body);
                float a = fn_802ABB10(p->body->model, 3, "fSplatXAngle");
                float b = fn_802ABB10(p->body->model, 3, "fSplatYAngle");
                fn_802057D4(p->body, a, 0.0f, 0.0f);
                fn_80205B5C(p->body, b, 0.0f, 0.0f);
            }
        }
        break;
    case 0xb7:
        p->f178 = 0;
        break;
    case 0xbd:
        p->state = 0xf;
        Zero(p->body->vel);
        Send(p, 0x2000d);
        fn_802F3C6C(lbl_803E0370);
        p->next = lbl_803D527C[0] + 1.0f;
        break;
    }
}
