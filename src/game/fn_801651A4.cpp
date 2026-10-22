#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-sweep: args=a2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_803D525C[];       // game state (+0x20 time)
extern F32 lbl_803D527C[];      // game time
extern char lbl_803D5340[];       // message dispatcher
extern char lbl_803E0370[];
extern GP(char) lbl_80404EDC;
extern F32 lbl_80406F88;        // degrees -> radians
extern F32 lbl_80364FB8[], lbl_80364FBC[], lbl_80364FC0[], lbl_80364FC4[], lbl_80364FC8[];
extern char lbl_80364F8C[], lbl_80364F98[], lbl_80364FA8[];
void fn_801CA6EC(char*, int, int, char*, char*);
void fn_8005559C(char*, int, int, float);
void fn_802F3C6C(char*);
void fn_80164F00(char*);
int fn_802ABAD4(char*, int, const char*);
float fn_802ABB10(char*, int, const char*);
int fn_8020CD84(Mtx33*, Mtx33*);
void fn_8020B4F8(char*);
void fn_802057D4(char*, float, float, float);
void fn_80205B5C(char*, float, float, float);
}
static inline void CopyM(Mtx33* d, Mtx33* s) {
    d->m[0] = s->m[0]; d->m[1] = s->m[1]; d->m[2] = s->m[2];
    d->m[3] = s->m[3]; d->m[4] = s->m[4]; d->m[5] = s->m[5];
    d->m[6] = s->m[6]; d->m[7] = s->m[7]; d->m[8] = s->m[8];
}
static inline void Fill(Vec3f* v, float k) { v->x = k; v->z = k; v->y = k; }
#define O F(char*, p, 0x154)
#define MSG(id) fn_801CA6EC(lbl_803D5340, id, 0, F(char*, p, 0), O ? O + 0x194 : 0)

// Messages for the owner-driven creature (p+0x150 state, p+0x154 owner, p+0x174 timer).
extern "C" void fn_801651A4(char* p, unsigned msg) {
    switch ((unsigned short)msg) {
    case 0xb3:
        F(int, p, 0x150) = 3;
        break;
    case 0xb5: {
        F(int, p, 0x150) = 0xd;
        char* g = lbl_803D525C;
        float k = lbl_80364FBC[0];
        F(float, p, 0x174) = F(float, g, 0x20) + lbl_80364FB8[0];
        F(Vec3f, O, 0x64) *= k;
        MSG(0x200bb);
        if (F(int, p, 0x1a0) != 0) {
            F(int, p, 0x150) = 0xe;
            F(float, p, 0x174) = F(float, g, 0x20) + k;
        }
        break;
    }
    case 0xb4: {
        float zero = lbl_80364FC0[0];
        Fill(&F(Vec3f, O, 0x64), zero);
        F(float, p, 0x1e0) = lbl_80406F88 * lbl_80364FC4[0];
        fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, zero);
        fn_802F3C6C(lbl_803E0370);
        if (F(int, p, 0x1a0) != 0) {
            fn_80164F00(p);
            F(int, p, 0x150) = 0xb;
            F(float, p, 0x174) = lbl_803D527C[0] + lbl_80364FC8[0];
        } else {
            int r = fn_802ABAD4(F(char*, O, 0x80), 3, lbl_80364F8C);
            F(int, p, 0x164) = r;
            if (r != 0) {
                F(int, p, 0x150) = 6;
                fn_802F3C6C(lbl_803E0370);
                Mtx33 m = F(Mtx33, F(char*, p, 0x164), 0x40);
                Mtx33 m2;
                if (fn_8020CD84(&m, &m2) != 0) CopyM(&m, &m2);
                Vec3f d = F(Vec3f, O, 0x34) - F(Vec3f, F(char*, p, 0x164), 0x34);
                F(Vec3f, p, 0x168) = d * m;
            } else {
                F(int, p, 0x150) = 0xa;
                F(float, p, 0x174) = lbl_803D527C[0] + lbl_80364FC8[0];
                Fill(&F(Vec3f, O, 0x64), zero);
                MSG(0x200bc);
                fn_8020B4F8(O);
                float a = fn_802ABB10(F(char*, O, 0x80), 3, lbl_80364F98);
                float b = fn_802ABB10(F(char*, O, 0x80), 3, lbl_80364FA8);
                fn_802057D4(O, a, zero, zero);
                fn_80205B5C(O, b, zero, zero);
            }
        }
        break;
    }
    case 0xb7:
        F(int, p, 0x178) = 0;
        break;
    case 0xbd:
        F(int, p, 0x150) = 0xf;
        Fill(&F(Vec3f, O, 0x64), lbl_80364FC0[0]);
        MSG(0x2000d);
        fn_802F3C6C(lbl_803E0370);
        F(float, p, 0x174) = lbl_803D527C[0] + lbl_80364FC8[0];
        break;
    default:
        break;
    }
}
