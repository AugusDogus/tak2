#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=3 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=8 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=8 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=3,a1+0x1ac=3 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/nodepool.h"
extern "C" {
extern char lbl_8038192C[], lbl_80381904[], lbl_80381928[];
int fn_8025D7B4(char*, int);
int fn_8026715C(int);
char* fn_80269C70(char* node, int a, int pool, int b, int c);
int fn_8025D08C(char*);
int fn_8025D044(char*);
void fn_801B77D8(char*, ...);            // printf-style log
}

// Create a 3D group instance: allocate a 0x78-byte node from the pool at +0x1a8, build the item
// (fn_80269C70), append it to the item array at +0x188 and log the channel usage. Returns 0 if no
// node could be allocated.
extern "C" int fn_8025C378(char* o, int a, int b, int c) {
    if (fn_8025D7B4(o, a)) return 1;
    NodePool* pl = (NodePool*)(o + 0x1a8);
    char* node = NpAlloc(pl, 0x78);
    if (!node) return 0;
    char* item = fn_80269C70(node, a, F(int, o, 0x180), b, fn_8026715C(c));
    NpAddBlock(F(Array<GP(char)>*, o, 0x188), item);
    int used = fn_8025D08C(o);
    int total = fn_8025D044(o);
    fn_801B77D8(lbl_8038192C, a, b, used, total, fn_8025D08C(o) > fn_8025D044(o) ? lbl_80381904 : lbl_80381928);
    return 1;
}
