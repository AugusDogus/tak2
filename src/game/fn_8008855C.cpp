#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Flags { U32 v; Flags(unsigned x) : v(x) {} Flags(const Flags& o) : v(o.v) {} };
struct Obj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Destroy(int); virtual void w7(); virtual void w8(); virtual void w9(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17(); virtual void w18(); virtual void w19(); virtual void w20(); virtual void w21(); virtual void w22(); virtual void w23(); virtual void w24(); virtual void w25(); virtual void w26(); virtual void w27(); virtual void w28(); virtual void w29(); virtual void w30(); virtual void w31(); virtual void w32(); virtual void w33(); virtual void w34(); virtual void w35(); virtual void w36(); virtual void w37(); virtual void w38(); virtual void w39(); virtual void w40(); virtual void w41(); virtual void w42(); virtual void w43(); virtual void w44(); virtual int Valid(); virtual void Start(); };
extern "C" {
extern char gAttrReader[];
void fn_801E1D20(char*, int);
char* Attr_ReadString(char*, char*, char*);
char* CreateActorByTypeName(const char*);
Flags fn_80087624(const char*);
void fn_80088368(void*, char*);
int fn_8020496C(char*, int);
void fn_80204A28(char*);
void fn_80204A04(char*);
}
// Create the object described by the current instance entry: factory by type name, validate
// (destroy if invalid), type flags, id, placement, start.
extern "C" char* fn_8008855C(void* a, int b)
{
    fn_801E1D20(gAttrReader, b);
    char* name = Attr_ReadString(gAttrReader, 0, 0);
    char* o = CreateActorByTypeName(name);
    if (!o) return 0;
    F(int, o, 0x264) = 1;
    if (!((Obj*)o)->Valid()) {
        ((Obj*)o)->Destroy(3);
        fn_801E1D20(gAttrReader, 0);
        return 0;
    }
    Flags f = fn_80087624(name);
    F(unsigned, o, 0x10) |= f.v;
    fn_80088368(a, o);
    fn_8020496C(o, 0);
    char* m = F(char*, F(char*, o, 0x80), 0xfc);
    if (m) {
        F(unsigned char, m, 4) |= 2;
        fn_80204A28(o);
        F(unsigned char, F(char*, F(char*, o, 0x80), 0xfc), 4) &= ~2;
        if (F(char*, F(char*, o, 0x80), 0xfc)) fn_80204A04(o);
    }
    ((Obj*)o)->Start();
    fn_801E1D20(gAttrReader, 0);
    return o;
}
