#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_8009C378(void*);                  // size of this class's record
int fn_8009C380(void* a);                // total record size
void fn_801F9900(char*, char*, int);     // base class save / load
int fn_802A5D44(int);                    // object by id
}
// Record layout (0x40 bytes).
struct Rec {
    Vec3f pos; F32 fc; F32 f10; U32 w14; U8 b18; char pad[7]; U32 id;
    unsigned a : 1; unsigned b : 1; unsigned c : 1; unsigned d : 1;
    F32 f28; F32 f2c; F32 f30; F32 f34; U32 w38; F32 f3c;
};
// Save (saving != 0) or load the actor's (o) own state to / from its record: position +0x5f0, +0x610, +0x614,
// +0x600, byte +0x5e8, the four flags +0x5e0 / +0x5fc / +0x604 / +0x608 (the top four bits of the record's word
// +0x24, a bitfield), +0x60c, +0x630..+0x640 and the linked object +0x5cc (stored as its id +0x108, 0 for none).
// The base class part follows the record; returns the total size.
extern "C" int fn_8009C3BC(char* o, Rec* rec, int saving)
{
    if (saving != 0) {
        rec->pos = F(Vec3f, o, 0x5f0);
        rec->fc = F(F32, o, 0x610);
        rec->f10 = F(F32, o, 0x614);
        rec->w14 = F(U32, o, 0x600);
        rec->b18 = F(U8, o, 0x5e8);
        rec->a = F(U32, o, 0x5e0);
        rec->b = F(U32, o, 0x5fc);
        rec->id = 0;
        rec->c = F(U32, o, 0x604);
        rec->d = F(U32, o, 0x608);
        rec->f28 = F(F32, o, 0x60c);
        rec->f2c = F(F32, o, 0x630);
        rec->f30 = F(F32, o, 0x634);
        rec->f34 = F(F32, o, 0x638);
        rec->w38 = F(U32, o, 0x63c);
        rec->f3c = F(F32, o, 0x640);
        if (F(char*, o, 0x5cc) != 0) rec->id = F(U32, F(char*, o, 0x5cc), 0x108);
    } else {
        F(Vec3f, o, 0x5f0) = rec->pos;
        F(F32, o, 0x610) = rec->fc;
        F(F32, o, 0x614) = rec->f10;
        F(U32, o, 0x600) = rec->w14;
        F(U8, o, 0x5e8) = rec->b18;
        F(U32, o, 0x5e0) = rec->a;
        F(U32, o, 0x5fc) = rec->b;
        F(S32, o, 0x5cc) = 0;
        F(U32, o, 0x604) = rec->c;
        F(U32, o, 0x608) = rec->d;
        F(F32, o, 0x60c) = rec->f28;
        F(F32, o, 0x630) = rec->f2c;
        F(F32, o, 0x634) = rec->f30;
        F(F32, o, 0x638) = rec->f34;
        F(U32, o, 0x63c) = rec->w38;
        F(F32, o, 0x640) = rec->f3c;
        if (rec->id != 0) F(S32, o, 0x5cc) = fn_802A5D44(rec->id);
    }
    fn_801F9900(o, (char*)rec + fn_8009C378(o), saving);
    return fn_8009C380(o);
}
