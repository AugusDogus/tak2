// ppcdiff-run: PPC_ARGS=a2=0x15,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x21,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x15,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x127,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000
// ppcdiff-run: PPC_ARGS=a2=0x15,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000
// ppcdiff-run: PPC_ARGS=a2=0x15,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0x40000000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0x40000000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x99,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x127,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0xbf800000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x128,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0x40000000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x128,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x15,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x128,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x127,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0xbf800000
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0x40000000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0xbf800000
// ppcdiff-run: PPC_ARGS=a2=0x21,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x127,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x15,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0x40000000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x128,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0xbf800000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92320000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0x92310000,a1+0x2bd0=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x23,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0x40000000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x136,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0,a1+0x2bbc=0x92310000,a1+0x2bd0=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x137,a4=0x92300000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=1,a1+0x2acc=5,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x96,a4=0x92310000 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0,a1+0x2bbc=0,a1+0x2bd0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x15,a4=0 PPC_POKE=0x80404F64=0x92000000,0x920003dc=0x92300000,0x920003e0=0x92310000,0x920003e4=2,a1+0x2bc8=0,a1+0x2acc=0,a1+0x2bfc=0x92300000,a1+0x2bbc=0,a1+0x2bd0=0x40000000
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Kart;
struct View;
struct Creature;
struct Handle { char p0[0x10]; U32 flags; };
extern "C" {
extern char lbl_803D5340[];              // message hub
extern GP(char) lbl_8040594C;
extern const U32 lbl_80405708;
void fn_800E37E8(Kart*);
void fn_800E301C(Kart*);
void fn_802E83C8(char*, int);
void fn_802E83A8(char*, int);
void fn_800E6894(Kart*);
void fn_800E68C8(Kart*);
void fn_800E7C10(Kart*);
void fn_800E7CA0(Kart*);
void fn_800EA3F8(View*, Creature*);
void fn_800B66BC(Creature*, const char*, int, int, float);
void fn_8020B34C(Creature*);
void fn_8020B644(Creature*);
void fn_800E7E38(Kart*, Vec3f, Vec3f, Mtx33, const char*, const char*, float, float, float, float, float, float);
void fn_80252418(Kart*);
void fn_801CA6EC(char*, int, int, Kart*, int);
}
struct LevelInfo { S32 pad; S32 level; };
struct PGlobals { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3dc - 0x3a4]; GP(Creature) players[2]; U32 count; Creature* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" GP(PGlobals) lbl_80404F64;
struct Body { VS5(a) virtual Creature* GetOwner(); };
struct Creature {
    char p0[0x28];
    GP(Creature) f28;
    char p2c[0x10c - 0x2c];
    U32 flags;                           // 0x10c
    char p110[0x1f8 - 0x110];
    S32 f1f8;
    char p1fc[0x374 - 0x1fc];
    GP(Body) mount;                      // 0x374
    GP(Creature) mountOwner;             // 0x378
    char p37c[0x534 - 0x37c];
    F32 f534;
    char p538[0x830 - 0x538];
    F32 f830;
    void Release()
    {
        f1f8 = 0;
        fn_8020B34C(this);
    }
    void SetMount(Body* b)
    {
        mount = b;
        if (b) {
            f28 = b->GetOwner();
            mountOwner = mount->GetOwner();
            if (lbl_80405708) mountOwner->flags |= lbl_80405708;
        } else {
            f28 = 0;
            mountOwner = 0;
        }
    }
};
struct View { char p0[0x8a8]; };         // one wheel
struct Wheel { S32 f0; View view; };
struct Axle { char p0[8]; Wheel wheel[2]; };
struct Object {
    char p0[0x30];
    VS8(a) VS3(b)                        // 0x30 vptr
    virtual void Show(int);
};
struct Kart : Object {
    Vec3f pos;                           // 0x34
    Mtx33 rot;                           // 0x40
    Vec3f vel, spin;                     // 0x64
    char p7c[0x190 - 0x7c];
    Body body;                           // 0x190
    char p194[0x5c0 - 0x194];
    Axle axle[2];                        // 0x5c0
    char p2880[0x2ac8 - 0x2880];
    F32 health;                          // 0x2ac8
    S32 shadow;                          // 0x2acc
    char p2ad0[0x2adc - 0x2ad0];
    U32 player;                          // 0x2adc
    char p2ae0[0x2bbc - 0x2ae0];
    GP(Creature) rider;                  // 0x2bbc
    char p2bc0[0x2bc8 - 0x2bc0];
    S32 active;                          // 0x2bc8
    F32 f2bcc, f2bd0;
    char p2bd4[0x2bfc - 0x2bd4];
    GP(Creature) f2bfc;
    Body* GetBody() { return &body; }
};
struct Damage { S32 f0, f4; Vec3f pos; char p14[4]; F32 radius, amount; };
struct Ptrs { GP(Creature) v[1]; GP(Creature)& operator[](int i) { return v[i]; } };
struct Riders { GP(Ptrs) data; Ptrs& List() { return *data; } };
static inline const Vec3f& Self(const Vec3f& v) { return v; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float DistSq(const Vec3f& a, const Vec3f& b)
{
    Vec3f d = a - b;
    return LenSq(Self(d));
}
// Message handler of a vehicle (damage/touch/grab/release ids 0x15..0x137).
extern "C" void fn_800E3250(Kart* p, int msg, void* d, Creature* who)
{
    switch ((U32)(U16)msg) {
    case 0x24:
        fn_800E37E8(p);
        break;
    case 0x128:
        fn_800E301C(p);
        p->f2bcc = 5.0f;
        if (p->f2bd0 > 0.0f) p->f2bd0 = 0.01f;
        p->health = 1.0f;
        p->Show(0);
        if (p->shadow) fn_802E83C8(lbl_8040594C, p->shadow);
        fn_800E6894(p);
        break;
    case 0x129:
        p->health = 3.39e38f;
        break;
    case 0x136: {
        int i = 0;
        while (((Riders*)d)->List()[i] == 0) i++;
        if ((int)PORT_ADDR(((Riders*)d)->List()[i]) == -1) break;
        p->rider = ((Riders*)d)->List()[i];
        ((Riders*)d)->List()[i] = 0;
        p->rider->flags |= 0x20000;
        fn_800B66BC(p->rider, "catapultdriver", 0, 0, 0.0f);
        p->rider->SetMount(p->GetBody());
        p->rider->f534 = 0.0f;
        p->rider->Release();
        fn_8020B644(p->rider);
        break;
    }
    case 0x21:
        fn_800E7C10(p);
        fn_800E7CA0(p);
        if (p->active) p->f2bcc = 1000.0f;
        break;
    case 0x96:
        if (p->player <= 1 && who == lbl_80404F64->Get(p->player)) {
            fn_800E7C10(p);
            fn_800E7CA0(p);
        }
        if (p->active) p->f2bcc = 1000.0f;
        break;
    case 0x127:
        p->f2bcc = 1000.0f;
        break;
    case 0x23:
        for (int a = 0; a <= 1; a++)
            for (int b = 0; b <= 1; b++) fn_800EA3F8(&p->axle[a].wheel[b].view, who);
        if (who == p->f2bfc) p->f2bfc = 0;
        if (who == p->rider) p->rider = 0;
        break;
    case 0x15:
        if (p->active && !(p->health < 0.0f)) {
            if (!(DistSq(p->pos, ((Damage*)d)->pos) >= ((Damage*)d)->radius * ((Damage*)d)->radius)) {
                p->health -= ((Damage*)d)->amount;
                if (!(p->health >= 0.0f)) {
                    fn_800E7E38(p, p->pos, p->vel, p->rot, "TRK_EXPLODE", "TRK_PART_SMOKE", 0.5f, 1.0f, 1.0f, 2.0f, 1.0f, 1.0f);
                    p->Show(1);
                    if (p->shadow) fn_802E83A8(lbl_8040594C, p->shadow);
                    fn_800E68C8(p);
                    fn_80252418(p);
                    p->f2bd0 = 3.39e38f;
                    fn_801CA6EC(lbl_803D5340, 0x80135, 0, p, 0);
                    if (p->rider) p->rider->f830 = 0.0f;
                }
            }
        }
        break;
    case 0x137:
        p->Show(1);
        if (p->shadow) fn_802E83A8(lbl_8040594C, p->shadow);
        fn_800E68C8(p);
        break;
    }
}
