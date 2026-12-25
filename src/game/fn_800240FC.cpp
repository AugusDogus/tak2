#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801D5A28(const char*);          // find object by name
int fn_80214620(void*, int);             // camera mode switch
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset
}
struct Info { char pad[0x10]; S32 players; };
struct Globals {
    char pad[0x3a0];
    GP(Info) info;
    char pad3a4[0x3dc - 0x3a4];
    GP(char) players[2];
    U32 count;
    char* Get(unsigned i) { return i < count ? players[i] : 0; }
    int Num() { return info->players; }
};
extern "C" GP(Globals) lbl_80404F64;

static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}

// Camera mode list; cur is the active mode object.
struct Modes {
    char pad[0x10];
    GP(char) cur;
    int Set(int id) { return fn_80214620(this, id); }
    char* Cur() { return cur; }
};
struct Camera {
    char pad[0x40];
    Vec3f pos;
    Mtx33 rot;
    Modes modes;             // +0x70
    S32 blend;               // +0x84
    F32 blendTime;
    F32 t;
    F32 f90;
    Vec3f fromPos;           // +0x94
    Mtx33 fromRot;           // +0xa0
    // Blend restart after a mode switch: blend time = k, and if blending is enabled, restart
    // from the current position and orientation.
    void Restart(float k)
    {
        t = k;
        if (blend) {
            t = blendTime;
            fromPos = pos;
            CopyMtx(fromRot, rot);
        }
    }
    char* Look() { return modes.Cur(); }
};

// Script (on, x, y, z, name): for every player camera, switch to look-at mode 6 aimed at the
// named object (or the player itself) with offset (x, y, z); off switches back to mode 10.
extern "C" void fn_800240FC(char* a, void* b) {
    int on = fn_802AB650(a, b);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    int own = 0;
    void* tgt = fn_801D5A28(fn_802AB73C(a, b, &own));
    Vec3f v;
    for (int i = 0; i < lbl_80404F64->Num(); i++) {
        char* p = lbl_80404F64->Get(i);
        Camera* cam = PORT_F(GP(Camera), p, 0x5bc4);
        if (on) {
            if (tgt) {
                v.Set(x, y, z);
                if (cam->modes.Set(6)) cam->Restart(0.0f);
                char* look = cam->Look();
                fn_80102178(look, tgt);
                fn_80102158(look, &v);
            } else {
                v.Set(x, y, z);
                if (cam->modes.Set(6)) cam->Restart(0.0f);
                char* look = cam->Look();
                fn_80102178(look, p);
                fn_80102158(look, &v);
            }
        } else {
            if (cam->modes.Set(10)) cam->Restart(0.0f);
        }
    }
}
