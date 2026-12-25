#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
struct Mtx44 { F32 m[16];
    void Identity() {
        m[0] = 1.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[3] = 0.0f;
        m[4] = 0.0f;
        m[5] = 1.0f;
        m[6] = 0.0f;
        m[7] = 0.0f;
        m[8] = 0.0f;
        m[9] = 0.0f;
        m[10] = 1.0f;
        m[11] = 0.0f;
        m[12] = 0.0f;
        m[13] = 0.0f;
        m[14] = 0.0f;
        m[15] = 1.0f;
    } };
extern "C" {
extern char lbl_8036E6D0[];
char* MemAlloc(int, int);
void* memset(void*, int, unsigned int);
void Instance__Initialize(char*, int, int);
int fn_801BD5C4(Pair*, char*, char*, int);
int fn_8026F790(char*);
int AnimMixer__Create(int, int);
char* BoneChainSet__CreateFromModel(char*);
void BoneChainSet__SetupAll(char*);
int fn_80084C18(char*);
int fn_8029AEA0(char*, int, int);
void Instance__SetHolographic(char*, int);
}
// Constructor from a definition: allocate and set up the model instance (or an empty one), its
// effect, identity transform, hidden; timers from the definition (owns its literals).
extern "C" char* fn_8008495C(char* o, char* d)
{
    F(char*, o, 0x50) = lbl_8036E6D0;
    F(int, o, 0x38) = 0;
    F(int, o, 0xc) = 0;
    F(char*, o, 0) = d;
    F(float, o, 0x4c) = F(float, d, 0x2c);
    char* m = MemAlloc(0x1cc, 8);
    F(char*, o, 0x30) = m;
    memset(m, 0, 0x1cc);
    Pair p;
    p.a = F(int, F(char*, o, 0), 4);
    p.b = 0;
    if (p.a) {
        Instance__Initialize(F(char*, o, 0x30), 0, 3);
        fn_801BD5C4(&p, F(char*, o, 0x30), F(char*, o, 0x30) + 0xb0, 1);
        int s = fn_8026F790(F(char*, o, 0x30));
        if (s) F(int, F(char*, o, 0x30), 0x174) = AnimMixer__Create(3, s);
        F(char*, o, 0x34) = BoneChainSet__CreateFromModel(F(char*, o, 0x30));
        if (F(char*, o, 0x34)) BoneChainSet__SetupAll(F(char*, o, 0x34));
        F(Mtx44, F(char*, o, 0x30), 0x10).Identity();
        fn_80084C18(o);
        fn_8029AEA0(F(char*, o, 0x30), 0, 0);
        if (F(unsigned, d, 0x40) & 0x200) Instance__SetHolographic(F(char*, o, 0x30), 1);
    } else {
        Instance__Initialize(F(char*, o, 0x30), 0, 0);
        F(char*, o, 0x34) = 0;
        memset(F(char*, o, 0x30), 0, 0xb0);
        F(Mtx44, F(char*, o, 0x30), 0x10).Identity();
        fn_80084C18(o);
    }
    F(float, o, 8) = 0.0f;
    F(int, o, 4) = F(int, F(char*, o, 0), 0x38);
    return o;
}
