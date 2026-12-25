#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct CmdDef { GP(const char) name; S32 type; };
extern "C" {
extern CmdDef lbl_80373EF4[];          // command keywords
extern S32 lbl_80404E6C;               // number of keywords
extern F32 lbl_8034BA84[];     // 0.0
extern const F32 lbl_8034BA88[];     // 1.0
int fn_80038374(char*, int, int, int); // read next token of the given kind
int strcasecmp(const char*, const char*);   // strcmp
void* MemAlloc(int, int);           // aligned alloc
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
        if (!strcasecmp(lbl_80373EF4[i].name, p + 0x1a8)) break;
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
    if (n > 0 && !F(void*, p, 0x214)) F(void*, p, 0x214) = MemAlloc(n * 0x3c, 8);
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
