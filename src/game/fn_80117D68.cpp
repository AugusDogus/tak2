// ppcdiff: vstk=0 vfill=1
#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int fn_80117CD0(char*);
void fn_80117CD8(char*);
char* fn_8010F4E0(char*);
void fn_8011A864(char*);
char* fn_80066874();
void fn_800FC350(char*);
void fn_8023D070(char*);
void fn_80110C5C(char*, int);
}
struct W3 { S32 w[3]; };
struct W1 { U32 w[1]; };
struct P1 { GP(char) w[1]; };      // one guest pointer (query result)
// Queryable sub-object (vptr at +4): slot 1 = Get(out).
struct Qry { S32 pad; virtual void q0(); virtual void Get(void* out); };
// State archive object (vptr at +0x220): slot 0 = Begin(), slot 1 = Pack(dst, flag).
struct Arc { char pad[0x220]; virtual void Begin(); virtual void Pack(char* dst, int flag); };
// Player (vptr at +0x30): slot 17 = Init(), slot 20 = Start().
struct Ply { char pad[0x30]; virtual void p0(); VS8(a) VS8(b) virtual void Init(); VS2(c) virtual void Start(); };

static inline unsigned Ins(unsigned d, unsigned s, int sh, int mb, int me) {
    unsigned r = (s << sh) | (s >> ((32 - sh) & 31));
    if (sh == 0) r = s;
    unsigned m = (0xffffffffu >> mb) & (0xffffffffu << (31 - me));
    return (d & ~m) | (r & m);
}

// Player state archive: flag != 0 saves the player T's state block into the buffer R (positions, rotation matrix, scalars, the 20
// slot records +0x23c/+0x1e8/+0xa4, the pickup flags and the query bits from the sub-objects T+0x3bc[...]), flag == 0 restores it
// (and re-initialises the camera/helpers afterwards). Both end with the archive object packing its own part behind the block.
extern "C" void fn_80117D68(char* T, char* R, int flag) {
    char* o = T + 0x3bc;
    float f31 = 0;
    if (flag != 0) {
        F(W3, R, 0) = F(W3, T, 0x1d0);
        F(W3, R, 0xc) = F(W3, T, 0x334);
        F(W3, R, 0x18) = F(W3, T, 0x340);
        F(W3, R, 0x24) = F(W3, T, 0x34c);
        F(W3, R, 0x30) = F(W3, T, 0x358);
        F(W3, R, 0x3c) = F(W3, T, 0x374);
        F(W3, R, 0x48) = F(W3, T, 0x3a4);
        F(W3, R, 0x54) = F(W3, T, 0x3b0);
        F(W3, R, 0x60) = F(W3, T, 0x6348);
        F(W3, R, 0x6c) = F(W3, T, 0x6354);
        F(S32, R, 0x78) = F(S32, T, 0x64e8);
        F(S32, R, 0x7c) = F(S32, T, 0x64ec);
        F(W3, R, 0x80) = F(W3, T, 0x64f0);
        F(W3, R, 0x8c) = F(W3, T, 0x64bc);
        F(W3, R, 0x98) = F(W3, T, 0x64c8);
        for (int k = 0; k < 9; k++) F(F32, R, 0x1a0 + k * 4) = F(F32, T, 0x380 + k * 4);
        F(S32, R, 0x1c4) = F(S32, T, 0x6524);
        F(F32, R, 0x1c8) = F(F32, T, 0x1e4);
        F(F32, R, 0x1cc) = F(F32, T, 0x21c);
        F(F32, R, 0x1d0) = F(F32, T, 0x220);
        F(F32, R, 0x1d4) = F(F32, T, 0x36c);
        F(F32, R, 0x1d8) = F(F32, T, 0x370);
        F(F32, R, 0x1dc) = F(F32, T, 0x6334);
        F(F32, R, 0x1e0) = F(F32, T, 0x6338);
        F(F32, R, 0x1e4) = F(F32, T, 0x64b8);
        F(S32, R, 0x238) = F(S32, T, 0x1dc);
        F(W3, R, 0x194) = F(W3, T, 0x64fc);
        for (int i = 0; i < 20; i++) {
            F(S32, R, 0x23c + i * 4) = F(S32, T, 0x62d0 + i * 4);
            F(F32, R, 0x1e8 + i * 4) = F(F32, T, 0x6280 + i * 4);
            F(W3, R, 0xa4 + i * 12) = F(W3, T, 0x6190 + i * 12);
        }
        F(S32, R, 0x298) = 0;
        F(S32, R, 0x28c) = 0;
        F(S32, R, 0x290) = 0;
        F(S32, R, 0x294) = 0;
        if (F(GP(char), T, 0x6364)) F(S32, R, 0x28c) = F(S32, F(GP(char), T, 0x6364), 0x108);
        if (F(GP(char), T, 0x64d8)) F(S32, R, 0x290) = F(S32, F(GP(char), T, 0x64d8), 0x108);
        if (F(GP(char), T, 0x64dc)) F(S32, R, 0x294) = F(S32, F(GP(char), T, 0x64dc), 0x108);
        if (F(GP(char), T, 0x64e0)) F(S32, R, 0x298) = F(S32, F(GP(char), T, 0x64e0), 0x108);
        PORT_TEMP0(W1, v8);
        PORT_TEMP0(P1, vc);
        ((Qry*)(char*)F(GP(char), T, 0x3bc))->Get(&v8);
        F(U32, R, 0x2a0) = Ins(F(U32, R, 0x2a0), v8.w[0], 31, 0, 0);
        ((Qry*)(char*)F(GP(char), o, 0x10))->Get(&v8);
        F(U32, R, 0x2a0) = Ins(F(U32, R, 0x2a0), v8.w[0], 30, 1, 1);
        ((Qry*)(char*)F(GP(char), o, 0x24))->Get(&v8);
        F(U32, R, 0x2a0) = Ins(F(U32, R, 0x2a0), v8.w[0], 29, 2, 2);
        ((Qry*)(char*)F(GP(char), o, 0x8))->Get(R + 0x2a4);
        ((Qry*)(char*)F(GP(char), o, 0xc))->Get(R + 0x2a8);
        ((Qry*)(char*)F(GP(char), o, 0x14))->Get(R + 0x2ac);
        ((Qry*)(char*)F(GP(char), o, 0x4))->Get(R + 0x2b0);
        ((Qry*)(char*)F(GP(char), o, 0x30))->Get(R + 0x2f4);
        ((Qry*)(char*)F(GP(char), o, 0x28))->Get(R + 0x30c);
        ((Qry*)(char*)F(GP(char), o, 0x1c))->Get(&vc);
        char* c = vc.w[0];
        if (c) F(S32, R, 0x324) = F(S32, c, 0x108);
        else F(S32, R, 0x324) = 0;
        char* r3 = fn_8010F4E0(T);
        if (r3) F(S32, R, 0x328) = F(S32, r3, 0x108);
        else F(S32, R, 0x328) = 0;
    } else {
        F(S32, T, 0x6320) = 1;
        F(W3, T, 0x1d0) = F(W3, R, 0);
        F(W3, T, 0x334) = F(W3, R, 0xc);
        F(W3, T, 0x340) = F(W3, R, 0x18);
        F(W3, T, 0x34c) = F(W3, R, 0x24);
        F(W3, T, 0x358) = F(W3, R, 0x30);
        F(W3, T, 0x374) = F(W3, R, 0x3c);
        F(W3, T, 0x3a4) = F(W3, R, 0x48);
        F(W3, T, 0x3b0) = F(W3, R, 0x54);
        F(W3, T, 0x6348) = F(W3, R, 0x60);
        F(W3, T, 0x6354) = F(W3, R, 0x6c);
        F(S32, T, 0x64e8) = F(S32, R, 0x78);
        F(S32, T, 0x64ec) = F(S32, R, 0x7c);
        F(W3, T, 0x64f0) = F(W3, R, 0x80);
        F(W3, T, 0x64bc) = F(W3, R, 0x8c);
        F(W3, T, 0x64c8) = F(W3, R, 0x98);
        for (int k = 0; k < 9; k++) F(F32, T, 0x380 + k * 4) = F(F32, R, 0x1a0 + k * 4);
        F(S32, T, 0x6524) = F(S32, R, 0x1c4);
        F(F32, T, 0x1e4) = F(F32, R, 0x1c8);
        f31 = F(F32, R, 0x1cc);
        F(F32, T, 0x21c) = f31;
        F(F32, T, 0x220) = F(F32, R, 0x1d0);
        F(F32, T, 0x36c) = F(F32, R, 0x1d4);
        F(F32, T, 0x370) = F(F32, R, 0x1d8);
        F(F32, T, 0x6334) = F(F32, R, 0x1dc);
        F(F32, T, 0x6338) = F(F32, R, 0x1e0);
        F(F32, T, 0x64b8) = F(F32, R, 0x1e4);
        F(S32, T, 0x1dc) = F(S32, R, 0x238);
        F(W3, T, 0x64fc) = F(W3, R, 0x194);
        for (int i = 0; i < 20; i++) {
            F(S32, T, 0x62d0 + i * 4) = F(S32, R, 0x23c + i * 4);
            F(F32, T, 0x6280 + i * 4) = F(F32, R, 0x1e8 + i * 4);
            F(W3, T, 0x6190 + i * 12) = F(W3, R, 0xa4 + i * 12);
        }
        F(S32, T, 0x64d8) = 0;
    }
    int n = fn_80117CD0(T);
    Arc* ar = F(GP(Arc), T, 0x5bf8);
    ar->Pack(R + n, flag);
    F(GP(Arc), T, 0x5bf8)->Begin();
    if (flag != 0) {
        fn_80117CD8(T);
        return;
    }
    if (F(S32, T, 0x62d0) != 0) {
        F(W3, T, 0x34) = F(W3, T, 0x6190);
        F(F32, T, 0x36c) = F(F32, T, 0x6280);
    }
    fn_8011A864(F(GP(char), T, 0x5bf8));
    ((Ply*)T)->Init();
    ((Ply*)T)->Start();
    char* base = fn_80066874();
    fn_800FC350(base + F(S32, T, 0x60fc) * 0x260 + 0x2d18);
    fn_8023D070(T);
    fn_80110C5C(T, 0);
    F(F32, T, 0x21c) = f31;
    F(S32, T, 0x6320) = flag;
}
