#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct CmdDef { GP(const char) name; S32 type; };
extern "C" {
extern CmdDef lbl_80373EF4[];          // command keywords
extern S32 lbl_80404E6C;               // number of keywords
extern F32 lbl_8034BA84[];     // 0.0
extern const F32 lbl_8034BA88[];     // 1.0
int fn_80038374(char*, int, int, int); // read next token of the given kind
int fn_80190C20(const char*, const char*);   // strcmp
void* fn_801BA0CC(int, int);           // aligned alloc
int fn_800344C4(char*);
int fn_80034C68(char*);
int fn_80034D78(char*);
int fn_800356E8(char*);
int fn_80035808(char*);
int fn_80035844(char*);
int fn_8003590C(char*);
int fn_80035A24(char*);
int fn_80035A74(char*);
int fn_80035B58(char*);
int fn_80035B78(char*);
int fn_80035BE0(char*);
int fn_80035CB0(char*);
}
struct Quat { F32 x, y, z, w; };

// Parse one command: keyword (looked up in the keyword table), then three ints (two ids and
// the record count, which sizes the 0x3c-byte record buffer), then the type-specific body.
extern "C" int fn_80034200(char* p, int a, int b, int c, int d) {
    F(int, p, 0x20) = a;
    F(int, p, 0x24) = b;
    F(int, p, 0x4) = c;
    F(int, p, 0x8) = d;
    float one = lbl_8034BA88[0];
    float zero = lbl_8034BA84[0];
    Vec3f* pos = &F(Vec3f, p, 0x68);
    pos->x = zero;
    pos->y = zero;
    pos->z = zero;
    Quat* rot = &F(Quat, p, 0x74);
    rot->x = zero;
    rot->y = zero;
    rot->z = zero;
    rot->w = one;
    Vec3f* scale = &F(Vec3f, p, 0x84);
    scale->x = one;
    scale->y = one;
    scale->z = one;
    if (!fn_80038374(p, 0, -1, -1)) return 0;
    int i;
    for (i = 0; i < lbl_80404E6C; i++)
        if (!fn_80190C20(lbl_80373EF4[i].name, p + 0x1a8)) break;
    if (i == lbl_80404E6C) return 0;
    const char* name = lbl_80373EF4[i].name;
    int type = lbl_80373EF4[i].type;
    F(const char*, p, 0x1c) = name;
    F(int, p, 0x18) = type;
    if (type == 1) return 1;
    if (!fn_80038374(p, 0x13, -1, -1)) return 0;
    F(int, p, 0xc) = F(int, p, 0x1a0);
    if (!fn_80038374(p, 0x14, -1, -1)) return 0;
    F(int, p, 0x10) = F(int, p, 0x1a0);
    if (!fn_80038374(p, 0x15, -1, -1)) return 0;
    int n = F(int, p, 0x1a0);
    F(int, p, 0x218) = n;
    if (n > 0 && !F(void*, p, 0x214)) F(void*, p, 0x214) = fn_801BA0CC(n * 0x3c, 8);
    F(int, p, 0x21c) = 0;
    switch (F(int, p, 0x18)) {
    case 2: if (!fn_800344C4(p)) return 0; break;
    case 3: if (!fn_80034C68(p)) return 0; break;
    case 4: if (!fn_80034D78(p)) return 0; break;
    case 5: if (!fn_800356E8(p)) return 0; break;
    case 6: if (!fn_80035808(p)) return 0; break;
    case 7: if (!fn_80035844(p)) return 0; break;
    case 8: if (!fn_8003590C(p)) return 0; break;
    case 9: if (!fn_80035A24(p)) return 0; break;
    case 10: if (!fn_80035A74(p)) return 0; break;
    case 12: if (!fn_80035B58(p)) return 0; break;
    case 11: if (!fn_80035B78(p)) return 0; break;
    case 13: if (!fn_80035BE0(p)) return 0; break;
    case 14: if (!fn_80035CB0(p)) return 0; break;
    default: return 0;
    }
    return 1;
}
// ppcdiff-run: PPC_RET=fn_80038374=0
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_80038374=1 PPC_POKE=0x80404E6C=2
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=1 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=2 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=3 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=4 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=5 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=6 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=7 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=8 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=9 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=10 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=11 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=12 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=13 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=14 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1,fn_800344C4=1,fn_80034C68=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=20 PPC_AFTER=fn_80038374:a1+0x1a0=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0,fn_80038374=1 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=5,a1+0x214=0x92600000 PPC_AFTER=fn_80038374:a1+0x1a0=0
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=5 PPC_RETSEQ=fn_80038374=1/0
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=5 PPC_RETSEQ=fn_80038374=1/1/0
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80190C20=0 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=5 PPC_RETSEQ=fn_80038374=1/1/1/0
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_80038374=1 PPC_POKE=0x80404E6C=3,a1+0x214=0,0x80373EF8=5 PPC_RETSEQ=fn_80190C20=1/1/0 PPC_AFTER=fn_80038374:a1+0x1a0=1
