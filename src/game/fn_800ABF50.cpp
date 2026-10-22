// ppcdiff-run: --sane PPC_ARGS=a3=1
// ppcdiff-run: --sane PPC_ARGS=a3=1 PPC_POKE=a1+0x4f4=0
// ppcdiff-run: --sane PPC_ARGS=a3=0
// ppcdiff-run: --sane PPC_ARGS=a3=0 PPC_POKE=a2+0xc=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int fn_800ABF0C(void*);                  // size of this class's record
int fn_800ABF14(void* a);                // total record size
void fn_801E3FF8(void* o, void* b, int mode);   // base class save / load
int fn_802A5D44(int);                    // object by id
}
// Record layout (0x1c bytes).
struct Rec {
    F32 f0; F32 f4; F32 f8; U32 id; U32 w10; U32 w14;
    unsigned a : 1; unsigned b : 1; unsigned c : 1; unsigned d : 1; unsigned e : 1; unsigned f : 1;
};
// Save (saving != 0) or load the trigger's (o) own state to / from its record: +0x4f0, +0x510, +0x514, +0x518,
// +0x534, the six flags +0x520..+0x530 and +0x53c (the top six bits of the record's word +0x18) and the linked
// object +0x4f4 (stored as its id +0x108, 0 for none). The base class part follows; returns the total size.
extern "C" int fn_800ABF50(char* o, Rec* rec, int saving)
{
    if (saving != 0) {
        rec->f0 = F(F32, o, 0x4f0);
        rec->f4 = F(F32, o, 0x510);
        rec->f8 = F(F32, o, 0x514);
        rec->id = 0;
        rec->w10 = F(U32, o, 0x518);
        rec->w14 = F(U32, o, 0x534);
        rec->a = F(U32, o, 0x520);
        rec->b = F(U32, o, 0x524);
        rec->c = F(U32, o, 0x528);
        rec->d = F(U32, o, 0x52c);
        rec->e = F(U32, o, 0x530);
        rec->f = F(U32, o, 0x53c);
        if (F(char*, o, 0x4f4) != 0) rec->id = F(U32, F(char*, o, 0x4f4), 0x108);
    } else {
        F(F32, o, 0x4f0) = rec->f0;
        F(F32, o, 0x510) = rec->f4;
        F(F32, o, 0x514) = rec->f8;
        F(U32, o, 0x518) = rec->w10;
        F(U32, o, 0x534) = rec->w14;
        F(U32, o, 0x520) = rec->a;
        F(U32, o, 0x524) = rec->b;
        F(U32, o, 0x528) = rec->c;
        F(U32, o, 0x52c) = rec->d;
        F(U32, o, 0x530) = rec->e;
        F(U32, o, 0x53c) = rec->f;
        if (rec->id != 0) F(S32, o, 0x4f4) = fn_802A5D44(rec->id);
    }
    fn_801E3FF8(o, (char*)rec + fn_800ABF0C(o), saving);
    return fn_800ABF14(o);
}
