#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=0,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=0,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=1,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=1,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=2,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=2,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=3,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=3,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=4,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=4,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=5,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=5,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0x3f800000,a1+0x18=0,a1+4=0,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0xbf800000,a1+0x18=0,a1+4=0,0x916002a4=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=0,0x916002a4=0x3f800000,a1+0x7c=0,0x91600074=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=0,0x916002a4=0x3f800000,a1+0x7c=0,0x91600074=0xbf800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=0,0x916002a4=0x3f800000,a1+0x7c=1,0x91600074=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=0,0x916002a4=0x3f800000,a1+0x7c=1,0x91600074=0xbf800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=1,0x9160020c=0,0x91600210=0,0x91600214=0,a1+0x5c=0xffffffff,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=1,0x9160020c=0,0x91600210=0,0x91600214=0,a1+0x5c=0,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=1,0x9160020c=1,0x91600210=0,0x91600214=0,a1+0x5c=0xffffffff,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=1,0x9160020c=1,0x91600210=0,0x91600214=0,a1+0x5c=0,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=2,0x9160020c=0,0x91600210=0,0x91600214=0,a1+0x5c=0xffffffff,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=2,0x9160020c=0,0x91600210=0,0x91600214=0,a1+0x5c=0,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=2,0x9160020c=1,0x91600210=0,0x91600214=0,a1+0x5c=0xffffffff,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=2,0x9160020c=1,0x91600210=0,0x91600214=0,a1+0x5c=0,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=3,0x9160020c=0,0x91600210=0,0x91600214=0,a1+0x5c=0xffffffff,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=3,0x9160020c=0,0x91600210=0,0x91600214=0,a1+0x5c=0,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=3,0x9160020c=1,0x91600210=0,0x91600214=0,a1+0x5c=0xffffffff,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=3,0x9160020c=1,0x91600210=0,0x91600214=0,a1+0x5c=0,0x916002a4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0,a1+0x98=0,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0x3f800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0,a1+0x98=0,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0xbf800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0,a1+0x98=1,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0x3f800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0,a1+0x98=1,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0xbf800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0x3f800000,a1+0x98=0,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0x3f800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0x3f800000,a1+0x98=0,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0xbf800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0x3f800000,a1+0x98=1,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0x3f800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x10=0x40000000,a1+0x18=0,a1+0x14=0,a1+4=3,0x916002a4=0x3f800000,a1+0x98=1,0x916004dc=0x40000000,a1+0x54=0x3f800000,0x91600074=0xbf800000,0x9160020c=0,0x91600210=0,0x91600214=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=4,a1+0x98=0,0x916004b8=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=4,a1+0x98=0,0x916004b8=1
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=4,a1+0x98=1,0x916004b8=0
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,0x91600034=0,0x9160003c=0,a1+0x10=0,a1+0x18=0,a1+4=4,a1+0x98=1,0x916004b8=1
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x3f800000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=0,a1+0x80=0,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x3f800000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=0,a1+0x80=1,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x3f800000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=1,a1+0x80=0,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x3f800000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=1,a1+0x80=1,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x41200000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=0,a1+0x80=0,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x41200000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=0,a1+0x80=1,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x41200000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=1,a1+0x80=0,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=0 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0x41200000,0x91600034=0,0x9160003c=0,0x91600038=0,a1+0x84=1,a1+0x80=1,a1+0x34=0x3f800000
// ppcdiff-run: PPC_RET=fn_801FC19C=1 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,a1+4=0
// ppcdiff-run: PPC_RET=fn_801FC19C=1 PPC_POKE=a1+0=0x91600000,0x91600064=0x3f800000,a1+0x38=0,a1+4=4,a1+0x98=0,0x916004b8=0
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Actor { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) virtual void Go(float f, void* p); };
extern "C" {
extern Vec3f lbl_803D5604;
extern Vec3f lbl_803D613C;
extern const F32 lbl_8037CE08[];
extern const F32 lbl_8037CE0C[];
extern const F32 lbl_8037CE10[];
extern const F32 lbl_8037CE14[];
extern const F32 lbl_8037CE18[];
extern const F32 lbl_8037CE1C[];
extern float lbl_80406F68, lbl_80406F6C, lbl_80406F70, lbl_80406F88;
float fn_8018C24C(float, float);
float fn_8018D424(float);  // sinf
float fn_8018D25C(float);  // cosf
void fn_801FAA04(void*);
int fn_801FC19C(void*);
void fn_801E2870(void*, int);
void fn_8020B4F8(void*);
void fn_80205680(void*, float);
void fn_80205D20(void*, float, float, float, float);
void fn_8023B8C8(void*, int, int, int, int);
void fn_801E8AE8(char* o, float f);
}
static inline float Yaw(float dx, float dz)
{
    float zero = lbl_8037CE08[0];
    if (dz == zero) {
        if (dx == zero)
            return zero;
        if (dx > zero)
            return lbl_80406F68 * lbl_8037CE0C[0];
        return -lbl_80406F68 * lbl_8037CE0C[0];
    }
    return fn_8018C24C(dx, dz);
}
static inline float Wrap(float a)
{
    float pi = lbl_80406F68;
    while (a < -pi)
        a += lbl_80406F6C;
    while (a > pi)
        a -= lbl_80406F6C;
    return a;
}
static inline int Busy(char* P)
{
    int b = 0;
    if (F(int, P, 0x20c) != 0 || F(int, P, 0x210) != 0 || F(int, P, 0x214) != 0)
        b = 1;
    return b;
}
static inline float TurnDiff(char* P, float ang)
{
    float diff = ang - F(float, P, 0x2a4);
    if (diff > lbl_8037CE10[0] || !(diff >= lbl_8037CE14[0]))
        diff = lbl_8037CE08[0];
    return Wrap(diff);
}
static inline void Finish(char* o)
{
    char* P = F(char*, o, 0);
    fn_801E2870(P, 0);
    fn_8020B4F8(P);
}
extern "C" int fn_801FA078(char* o)
{
    fn_801FAA04(o);
    float rad = F(float, o, 0x38);
    float zero = lbl_8037CE08[0];
    if (rad != zero) {
        char* P = F(char*, o, 0);
        Vec3f d(F(float, P, 0x34) - lbl_803D5604.x, F(float, P, 0x38) - lbl_803D5604.y, F(float, P, 0x3c) - lbl_803D5604.z);
        float dist2 = d.x * d.x + d.z * d.z;
        if (!(dist2 > rad)) {
            if (F(int, o, 0x84) != 0 && !(dist2 >= rad)) {
                float dz = lbl_803D5604.z - F(float, P, 0x3c);
                float dx = lbl_803D5604.x - F(float, P, 0x34);
                float ang = Yaw(dx, dz);
                float s = fn_8018D424(ang);
                float c = fn_8018D25C(ang);
                s = s * F(float, o, 0x34);
                F(float, F(char*, o, 0), 0x34) = lbl_803D5604.x - s;
                c = c * F(float, o, 0x34);
                F(float, F(char*, o, 0), 0x3c) = lbl_803D5604.z - c;
            }
            if (F(int, o, 0x80) != 0)
                Finish(o);
            return 2;
        }
    }
    {
        char* P = F(char*, o, 0);
        float x = F(float, P, 0x64), z = F(float, P, 0x6c);
        if (x * x + z * z != lbl_8037CE08[0]) {
            if (fn_801FC19C(o) != 0) {
                Finish(o);
                return 3;
            }
        }
    }
    int st = F(int, o, 4);
    char* P = F(char*, o, 0);
    switch (st) {
    case 0: {
        float ang = Yaw(F(float, o, 0x10) - F(float, P, 0x34), F(float, o, 0x18) - F(float, P, 0x3c));
        float diff = TurnDiff(P, ang);
        if (__builtin_fabsf(diff) < lbl_80406F88 * lbl_8037CE18[0]) {
            fn_80205680(F(void*, o, 0), ang);
            fn_8020B4F8(F(void*, o, 0));
            F(int, o, 4) = 2;
            break;
        }
        char* Q = F(char*, o, 0);
        F(Vec3f, Q, 0x64) = lbl_803D613C;
        fn_80205D20(F(void*, o, 0), ang, F(float, o, 0x54), lbl_8037CE08[0], lbl_8037CE08[0]);
        int snd = F(int, o, 0x64);
        if (!(F(float, F(char*, o, 0), 0x74) <= lbl_8037CE08[0]))
            snd = F(int, o, 0x60);
        if (snd != -1)
            fn_8023B8C8(F(void*, o, 0), snd & 0xffff, 1, 0, 0);
        if (F(int, o, 0x7c) != 0) {
            F(int, o, 4) = 2;
            char* A = F(char*, o, 0);
            fn_801E8AE8(A, F(float, A, 0x4dc));
            F(float, o, 0x50) = F(float, F(char*, o, 0), 0x4dc);
        } else
            F(int, o, 4) = 1;
        break;
    }
    case 1:
        if (!Busy(F(char*, o, 0)))
            F(int, o, 4) = 2;
        break;
    case 2: {
        int ns;
        if (Busy(F(char*, o, 0))) {
            fn_801E8AE8(F(char*, o, 0), F(float, F(char*, o, 0), 0x4dc));
            ns = 3;
        } else {
            Actor* a = F(Actor*, o, 0);
            a->Go(lbl_8037CE08[0], o + 0x10);
            ns = 4;
        }
        F(int, o, 4) = ns;
        F(float, o, 0x50) = F(float, F(char*, o, 0), 0x4dc);
        if (F(int, o, 0x5c) != -1)
            fn_8023B8C8(F(void*, o, 0), F(unsigned short, o, 0x5e), 1, 0, 0);
        break;
    }
    case 3: {
        char* Q = o + 0x10;
        float ang = Yaw(F(float, Q, 0) - F(float, P, 0x34), F(float, Q, 8) - F(float, P, 0x3c));
        float diff = TurnDiff(P, ang);
        if (__builtin_fabsf(diff) < lbl_80406F88 * lbl_8037CE18[0]) {
            fn_80205680(F(void*, o, 0), ang);
            fn_8020B4F8(F(void*, o, 0));
        } else if (F(int, o, 0x98) != 0) {
            fn_80205D20(F(void*, o, 0), ang, F(float, o, 0x54), lbl_8037CE08[0], lbl_8037CE08[0]);
        } else {
            char* A = F(char*, o, 0);
            float k = F(float, A, 0x4dc) / F(float, o, 0x54);
            Vec3f q(F(float, A, 0x34), F(float, A, 0x38), F(float, A, 0x3c));
            Vec3f d(q.x - F(float, Q, 0), q.y - F(float, Q, 4), q.z - F(float, Q, 8));
            float k4 = k * lbl_8037CE1C[0];
            k4 = k * k4;
            float dist2 = d.x * d.x + d.z * d.z;
            int far = 1;
            if (!(dist2 >= k4)) {
                float hd = F(float, A, 0x2a4);
                if (F(float, A, 0x74) <= lbl_8037CE08[0])
                    hd -= lbl_80406F70;
                else
                    hd += lbl_80406F70;
                Vec3f p(F(float, A, 0x34), F(float, A, 0x38), F(float, A, 0x3c));
                float s1 = fn_8018D424(hd) * k;
                float c1 = fn_8018D25C(hd) * k;
                Vec3f t(s1, lbl_8037CE08[0], c1);
                Vec3f q2(p.x + t.x, p.y + t.y, p.z + t.z);
                float kk = k * k;
                Vec3f d2(q2.x - F(float, Q, 0), q2.y - F(float, Q, 4), q2.z - F(float, Q, 8));
                float dd = d2.x * d2.x + d2.z * d2.z;
                if (!(dd >= kk)) {
                    F(Vec3f, F(char*, o, 0), 0x64) = lbl_803D613C;
                    F(int, o, 0x7c) = 0;
                    F(int, o, 4) = 0;
                    return 0;
                }
            }
            if (far)
                fn_80205D20(F(void*, o, 0), ang, F(float, o, 0x54), lbl_8037CE08[0], lbl_8037CE08[0]);
        }
        if (Busy(F(char*, o, 0))) {
            fn_801E8AE8(F(char*, o, 0), F(float, F(char*, o, 0), 0x4dc));
            F(float, o, 0x50) = F(float, F(char*, o, 0), 0x4dc);
        } else {
            Actor* a = F(Actor*, o, 0);
            a->Go(lbl_8037CE08[0], Q);
            F(int, o, 4) = 4;
            F(float, o, 0x50) = F(float, F(char*, o, 0), 0x4dc);
        }
        break;
    }
    case 4:
        if (F(int, o, 0x98) != 0)
            F(int, o, 4) = 3;
        else if (F(int, P, 0x4b8) == 0) {
            F(Vec3f, P, 0x64) = lbl_803D613C;
            fn_8020B4F8(F(void*, o, 0));
            return 1;
        }
        break;
    case 5:
        F(Vec3f, P, 0x64) = lbl_803D613C;
        fn_8020B4F8(F(void*, o, 0));
        return 1;
    default:
        break;
    }
    {
        char* P2 = F(char*, o, 0);
        float x = F(float, P2, 0x64), z = F(float, P2, 0x6c);
        if (x * x + z * z != lbl_8037CE08[0] && fn_801FC19C(o) != 0) {
            Finish(o);
            return 3;
        }
    }
    return 0;
}
