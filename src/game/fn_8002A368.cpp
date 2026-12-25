#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_802AB73C(void*, void*, S32*);
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset
int fn_8026C034(void);

int fn_8026C3A4(int, const char*, int);
int fn_8020E6CC(void*, void*);
int fn_8026F560(int, void*);
}
struct Mtx44 { F32 m[16]; };
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct CamMode {
    char pad[0xc];
    virtual void v0();
    virtual void GetMatrix(Mtx44* out);   // +0x10
};

// Script (curve): set the named curve's transform from the player camera's look-at matrix.
extern "C" void fn_8002A368(char* a, void* b) {
    int own = 0;
    char* name = fn_802AB73C(a, b, &own);
    int c = fn_8026C3A4(fn_8026C034(), name, -1);
    char* p = ((Globals*)lbl_80404F64)->Get(0);
    Mtx44 M, N;
    ((CamMode*)fn_8021467C(F(char*, p, 0x5bc4) + 0x70, 6))->GetMatrix(&M);
    fn_8020E6CC(&M, &N);
    fn_8026F560(c, &N);
}
