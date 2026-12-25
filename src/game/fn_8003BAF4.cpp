#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gCameraMgr;             // spawn point table (0xe0-byte entries)
extern const F32 lbl_8034BDCC[];
int fn_80214620(void*, int);
void* CameraList_Find(void*, int);
void fn_800FC350(void*);
void fn_80217568(void*, Vec3f*);
char* SceneMgr__FindSceneByType(int);                // camera
}
struct Rot33 { F32 m[9]; };
struct Lens {
    F32 pad[2];
    F32 fov;                      // +0x08
    F32 aspect;                   // +0x0c
    char pad2[0x58];
    S32 dirty;                      // +0x68
    char pad3[0x1c];
    S32 dirty2;                     // +0x88
    void SetFov(float v) {
        if (fov != v) {
            fov = v;
            dirty2 = 1;
            dirty = 1;
        }
    }
    void SetAspect(float v) {
        if (aspect != v) {
            aspect = v;
            dirty2 = 1;
            dirty = 1;
        }
    }
};
static inline void Copy(Rot33* d, const Rot33* s) {
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[3] = s->m[3];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[7] = s->m[7];
    d->m[8] = s->m[8];
}
#define ENTRY ((char*)(F(int, p, 0x64) * 0xe0 + (int)gCameraMgr))
static inline void Blend(char* p, int id) {
    char* e = (char*)(F(int, p, 0x64) * 0xe0);
    e += (int)gCameraMgr;
    if (fn_80214620(e + 0x70, id)) {
        F(float, e, 0x8c) = lbl_8034BDCC[0];
        if (F(int, e, 0x84)) {
            F(float, e, 0x8c) = F(float, e, 0x88);
            F(Vec3f, e, 0x94) = F(Vec3f, e, 0x40);
            Copy(&F(Rot33, e, 0xa0), &F(Rot33, e, 0x4c));
        }
    }
}

// Hand the camera back after a cutscene: blend from the spawn point's camera (sub-id 10 when
// flag 0x40000, else the saved one), restore its target and the lens.
extern "C" void fn_8003BAF4(char* p) {
    if (F(unsigned, p, 0x4c) & 0x40000) {
        Blend(p, 10);
        fn_800FC350(CameraList_Find(ENTRY + 0x70, 10));
    } else {
        Blend(p, F(int, p, 0x68));
    }
    fn_80217568(CameraList_Find(ENTRY + 0x70, 4), &F(Vec3f, p, 0x6c));
    ((Lens*)(SceneMgr__FindSceneByType(0) + 0xc))->SetFov(F(float, p, 0x78));
    ((Lens*)(SceneMgr__FindSceneByType(0) + 0xc))->SetAspect(F(float, p, 0x7c));
}
