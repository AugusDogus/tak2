// ppcdiff-plain: off with moderate random values (--sane) the record loop count read from the stubbed fn_80274F60 block is unbounded (step limit); the steered runs below fix the count and pass with and without --sane
// ppcdiff-coverage: the 98 uncovered instructions are dead for this caller: PoolInit tests the length it has just set to 0x20 (both inlined copies), and ArrAdd grow/insert paths need a full array, but the arrays were created empty a few lines earlier
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_POKE=0x9290001c=0x01000000,0x92500034=0x92510000,0x925010e4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_POKE=0x9290001c=0x03000000,0x92500034=0x92510000,0x925010e4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_FEWVALS=3 PPC_CMPVALS=1 PPC_POKE=0x9290001c=0x02000000,0x92500034=0x92510000,0x925010e4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_POKE=0x9290001c=0x01000000,0x92500034=0x92510000,0x925010e4=0x92700000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/ptrarr.h"
extern "C" {
extern char lbl_8037F724[];
extern F32 lbl_8037F72C[], lbl_8037F730[];
char* fn_80274F60(int, const char*, int, S32*);   // load resource blob // out a4=1
void fn_801BAC74(void*);                 // free engine heap block
void* fn_801BA0CC(int, int);             // engine heap alloc
void* fn_801BB8D8(int);                  // new
void fn_80237904(F32*);                // in a1=4
void fn_8021CF54(char*, int, int);
void fn_8021D368(char*);
}

static inline unsigned Sw(unsigned v) {
    return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24);
}
static inline void SwapWords(char* p, int n) {
    for (int i = 0; i < n; i++) F(unsigned, p, i * 4) = Sw(F(unsigned, p, i * 4));
}
// Pool header: free list +0, block length +4 (0x20), block array +8, +0xc cleared.
static inline void PoolInit(char* p) {
    F(int, p, 0) = 0;
    F(int, p, 4) = 0x20;
    F(int, p, 0xc) = 0;
    char* a = (char*)fn_801BB8D8(0x18);
    if (F(int, p, 4) == 0) {
        F(char*, a, 0) = (char*)fn_801BB95C(4);
        F(int, a, 8) = 1;
        F(int, a, 0x14) = 0;
        F(char*, p, 8) = a;
        F(int, a, 4) = 0;
        F(int, a, 0xc) = 0;
    } else {
        F(char*, a, 0) = (char*)fn_801BB95C(0x20);
        F(int, a, 8) = 8;
        F(int, a, 0xc) = 4;
        F(int, a, 0x14) = 0;
        F(char*, p, 8) = a;
        F(int, a, 4) = 0;
    }
    F(int, a, 0x10) = 0;
}
// New block of `count` nodes of `size` bytes, linked into the pool's free list.
static inline void PoolGrow(char* p, int size, int count) {
    char* buf = (char*)fn_801BB95C(size * count);
    if (buf && ArrAdd(F(char*, p, 8), buf)) {
        char* n = buf;
        char* last = buf;
        for (int i = 0; i < count; i++) {
            if (i == count - 1) last = n;
            F(char*, n, 0) = n + size;
            n += size;
        }
        F(char*, last, 0) = F(char*, p, 0);
        F(char*, p, 0) = buf;
    }
}
static inline void RingInit(char* r, char* a, int cap, int grow) {
    F(char*, a, 0) = (char*)fn_801BB95C(0x100);
    F(int, a, 0xc) = grow;
    F(int, a, 4) = 0;
    F(int, a, 8) = cap;
    F(int, a, 0x10) = 0;
    F(int, a, 0x14) = 0;
}

// Create the collision manager from resource 0x283: byte-swap the blob (header words 0..7, then 7 words per record from +0x20),
// rebuild the node pool at +4 (0x1c000 bytes) and, on first use, the spatial grid object at +0x10e4 (two node pools of 32 x 0x30 and
// 64 x 0x20 bytes, two 0x100 byte tables) sized to the blob's bounds grown by a margin.
extern "C" int fn_8021C004(char* self, int arg) {
    int size;
    char* blob = fn_80274F60(0x283, lbl_8037F724, arg, &size);
    F(char*, self, 0) = blob;
    if (!blob || size == 0) return 0;
    SwapWords(blob, 7);
    SwapWords(blob + 0x1c, 1);
    int n = F(int, blob, 0x1c);
    for (int i = 0; i < n; i++) SwapWords(blob + 0x20 + i * 0x1c, 7);
    char* pool = self + 4;
    if (F(char*, self, 4) && F(int, pool, 4)) fn_801BAC74(F(char*, self, 4));
    F(char*, pool, 0) = (char*)fn_801BA0CC(0x1c000, 8);
    F(int, pool, 0x18) = 0;
    F(int, pool, 0x14) = 0x1c000;
    F(int, pool, 4) = 1;
    F(int, pool, 8) = 0x1c000;
    F(int, pool, 0xc) = F(int, F(char*, pool, 0x30), 0xc);
    F(int, pool, 0x10) = F(int, F(char*, pool, 0x30), 0x10);
    F(char*, self, 0x10d8) = pool;
    float b[4];
    b[0] = F(float, blob, 0x4);
    b[1] = F(float, blob, 0xc);
    b[2] = F(float, blob, 0x10);
    b[3] = F(float, blob, 0x18);
    if (F(int, self, 0x10e4) == 0) {
        char* g = (char*)fn_801BB8D8(0x74);
        F(int, g, 0x10) = 0;
        F(int, g, 0x14) = 0;
        F(int, g, 0x18) = 0;
        F(int, g, 0x1c) = 0;
        PoolInit(g + 0x30);
        float k = lbl_8037F72C[0];
        float k2 = k * k;
        PoolGrow(g + 0x30, 0x30, 0x20);
        PoolInit(g + 0x40);
        PoolGrow(g + 0x40, 0x20, 0x40);
        {
            char* a = (char*)fn_801BB8D8(0x18);
            F(char*, a, 0) = (char*)fn_801BB95C(0x100);
            F(int, a, 0xc) = 0x20;
            F(int, a, 4) = 0;
            F(int, a, 8) = 0x40;
            F(int, a, 0x10) = 0;
            F(int, a, 0x14) = 0;
            F(char*, g, 0x50) = a;
            F(int, g, 0x54) = 0;
        }
        F(char*, g, 0x5c) = (char*)fn_801BB95C(0x100);
        F(int, g, 0x68) = 0x40;
        F(int, g, 0x70) = 0;
        F(int, g, 0x60) = 0;
        F(int, g, 0x64) = 0x40;
        F(int, g, 0x6c) = 0;
        float r[4];
        r[0] = b[0]; r[1] = b[1]; r[2] = b[2]; r[3] = b[3];
        if (!OLe(r[0], r[2])) { float t = r[0]; r[0] = r[2]; r[2] = t; }
        if (!OLe(r[1], r[3])) { float t = r[1]; r[1] = r[3]; r[3] = t; }
        fn_80237904(r);
        float mx = (r[2] - r[0]) * lbl_8037F730[0];
        float my = (r[3] - r[1]) * lbl_8037F730[0];
        F(char*, self, 0x10e4) = g;
        F(int, g, 0x20) = 0;
        F(float, g, 0x58) = k2;
        F(int, g, 0x2c) = 0;
        F(float, g, 0x8) = r[2] + mx;
        F(float, g, 0xc) = r[3] + my;
        F(float, g, 0x0) = r[0] - mx;
        F(float, g, 0x4) = r[1] - my;
        F(int, g, 0x28) = 0;
        F(int, g, 0x24) = 0;
    }
    fn_8021CF54(self, 0, arg);
    fn_8021D368(self);
    return 1;
}
