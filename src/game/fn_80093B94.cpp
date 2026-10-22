// ppcdiff-run: --sane PPC_ARGS=a3=1
// ppcdiff-run: --sane PPC_ARGS=a3=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
unsigned fn_8008640C(char*);               // id of a held object reference
void* fn_80086358(void*, int);             // resolve an object reference by id
int fn_80093B50(void*);                    // size of this class's record
int fn_80093B58(void*);                    // total record size
void fn_801F9900(char*, char*, int);       // base class save / load
}
struct Rec {
    U32 magic; F32 f; U32 id; U32 w;
    Vec3f v;
    unsigned a : 1; unsigned b : 1; unsigned c : 1; unsigned d : 1; unsigned e : 1;
};
// Save (saving != 0) / load of a pickup-like object: magic, the +0x788 float, the held reference (+0x5cc) by id,
// a word, five flags and a vector, then the base class record after this one.
extern "C" int fn_80093B94(char* o, Rec* rec, int saving)
{
    if (saving != 0) {
        rec->magic = 0x12345678;
        rec->f = F(F32, o, 0x788);
        rec->id = fn_8008640C(o + 0x5cc);
        rec->w = F(U32, o, 0x77c);
        rec->a = F(U32, o, 0x780);
        rec->b = F(U32, o, 0x784);
        rec->c = F(U32, o, 0x790);
        rec->d = F(U32, o, 0x78c);
        rec->v = F(Vec3f, o, 0x794);
        rec->e = F(U32, o, 0x7a0);
    } else {
        F(F32, o, 0x788) = rec->f;
        F(U32, o, 0x77c) = rec->w;
        F(U32, o, 0x780) = rec->a;
        F(U32, o, 0x784) = rec->b;
        F(U32, o, 0x790) = rec->c;
        F(U32, o, 0x78c) = rec->d;
        F(Vec3f, o, 0x794) = rec->v;
        F(U32, o, 0x7a0) = rec->e;
        fn_80086358(o + 0x5cc, rec->id);
    }
    fn_801F9900(o, (char*)rec + fn_80093B50(o), saving);
    return fn_80093B58(o);
}
