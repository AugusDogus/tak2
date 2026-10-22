#ifndef GAME_PAIRCLS_H
#define GAME_PAIRCLS_H
// Pair contact records for two collision shapes (shared by fn_8021EF84 and fn_80222A60): picks the class from the two shape types (th >= tl),
// allocates it from the pool (or the heap), runs its overlap test and returns the record when the shapes touch (0 otherwise; failed records are
// deleted). Needs game/fcmp.h, game/pool.h, game/rayhit.h (RhIsType) and the F() macro.
extern "C" {
#ifndef TAK2_HOST
extern char lbl_8037FE78[], lbl_8037FE60[], lbl_8037A2E0[], lbl_8037FDD0[], lbl_8037FE18[], lbl_803736A8[], lbl_8037FE90[], lbl_8037FE00[];
#else
#define lbl_8037FE78 ((char*)GM(0x8037FE78))
#define lbl_8037FE60 ((char*)GM(0x8037FE60))
#define lbl_8037A2E0 ((char*)GM(0x8037A2E0))
#define lbl_8037FDD0 ((char*)GM(0x8037FDD0))
#define lbl_8037FE18 ((char*)GM(0x8037FE18))
#define lbl_803736A8 ((char*)GM(0x803736A8))
#define lbl_8037FE90 ((char*)GM(0x8037FE90))
#define lbl_8037FE00 ((char*)GM(0x8037FE00))
#endif
#ifndef TAK2_HOST
extern char lbl_8037FEF0[], lbl_8037FF08[], lbl_8037FDA0[], lbl_8037FDE8[], lbl_8037FD88[];
#else
#define lbl_8037FEF0 ((char*)GM(0x8037FEF0))
#define lbl_8037FF08 ((char*)GM(0x8037FF08))
#define lbl_8037FDA0 ((char*)GM(0x8037FDA0))
#define lbl_8037FDE8 ((char*)GM(0x8037FDE8))
#define lbl_8037FD88 ((char*)GM(0x8037FD88))
#endif
#ifndef TAK2_HOST
extern unsigned lbl_80407034, lbl_80406FE8, lbl_80407018, lbl_80406F9C, lbl_80406FDC, lbl_80406F94, lbl_80407050, lbl_80406FFC, lbl_80407048;
#else
#define lbl_80407034 (Ref<unsigned>(GM(0x80407034)))
#define lbl_80406FE8 (Ref<unsigned>(GM(0x80406FE8)))
#define lbl_80407018 (Ref<unsigned>(GM(0x80407018)))
#define lbl_80406F9C (Ref<unsigned>(GM(0x80406F9C)))
#define lbl_80406FDC (Ref<unsigned>(GM(0x80406FDC)))
#define lbl_80406F94 (Ref<unsigned>(GM(0x80406F94)))
#define lbl_80407050 (Ref<unsigned>(GM(0x80407050)))
#define lbl_80406FFC (Ref<unsigned>(GM(0x80406FFC)))
#define lbl_80407048 (Ref<unsigned>(GM(0x80407048)))
#endif
void* fn_801BB8D8(int);
void fn_801C14E8(char*);
int fn_80226984(char*);
void fn_8022BB40(char*);
void fn_802250D8(char*);
int fn_8022961C(char*);
void fn_802198D0(char*);
void fn_8022411C(char*);
int fn_8021912C(char*);
void fn_802334F4(char*);
void fn_8022615C(char*);
int fn_80232E3C(char*);
}
// Take `size` bytes from the pool (0 if it is full); nodes carry their offset/links in +4..+0xc.
static inline char* Carve(char* p, int size) {
    int top = F(int, p, 0xc);
    if ((unsigned)(top + size) >= F(unsigned, p, 0x14)) return 0;
    char* n = F(char*, p, 0) + top;
    F(int, n, 4) = F(int, p, 0x10);
    int t = F(int, p, 0xc);
    F(int, p, 0x10) = t;
    F(int, p, 0xc) = t + size;
    F(int, n, 8) = t + size;
    F(int, n, 0xc) = F(int, p, 0xc);
    return n;
}
static inline char* NewNode(char* pool, int size) {
    if (pool) return Carve(pool, size);
    return (char*)fn_801BB8D8(size);
}
// Initialise the common header of a pair record: pool, vtable, kind and the two shapes (order per class), flags cleared.
static inline void PairHead(char* n, char* pool, char* vt, int kind, char* s1, char* s2) {
    F(char*, n, 0) = pool;
    F(char*, n, 0x10) = vt;
    F(int, n, 0x14) = kind;
    F(char*, n, 0x18) = s1;
    F(char*, n, 0x1c) = s2;
    F(int, n, 0x20) = 0;
}
// shared tail: a pair record built with the sub-record layout 0x28/0x68 (kinds 2 and 9 and 5)
static inline void SubRecs(char* n, char* pool) {
    F(int, n, 0x28) = 5;
    F(int, n, 0x3c) = 0; F(int, n, 0x2c) = 0; F(int, n, 0x30) = 0; F(int, n, 0x34) = 0; F(int, n, 0x38) = 0;
    F(int, n, 0x68) = 0; F(int, n, 0x7c) = 0; F(int, n, 0x74) = 0; F(int, n, 0x78) = 0;
    F(char*, n, 0x48) = pool;
}

static inline char* MakePair(char* hi, char* lo, char* pool) {
    int th = F(int, hi, 0), tl = F(int, lo, 0);
    char* n;
    switch (th) {
    case 1:
        if (tl != 0) return 0;
        n = NewNode(pool, 0x7f0);
        if (!n) return 0;
        F(char*, n, 0) = pool; F(char*, n, 0x10) = lbl_8037A2E0; F(int, n, 0x14) = 0;
        F(char*, n, 0x18) = hi; F(char*, n, 0x1c) = lo;
        fn_801C14E8(n + 0x5c);
        F(int, n, 0x48) = 0; F(char*, n, 0x50) = pool; F(int, n, 0x34) = 0;
        if (fn_80226984(n)) return n;
        PoolDelete(n);
        return 0;
    case 2:
        if (tl == 0) {
            n = NewNode(pool, 0xb0);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FDD0, 2, hi, lo);
            SubRecs(n, pool);
            F(int, n, 0xa8) = 0; F(int, n, 0xac) = 0;
            if (!(F(unsigned, n, 0x20) & lbl_80407034)) fn_8022BB40(n);
            if (F(int, n, 0x24)) return n;
            PoolDelete(n);
        } else if (tl == 1) {
            n = NewNode(pool, 0x94);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FE18, 1, lo, hi);
            F(int, n, 0x70) = 0;
            if (!(F(unsigned, n, 0x20) & lbl_80406FE8)) fn_802250D8(n);
            if (F(int, n, 0x24)) return n;
            PoolDelete(n);
        } else if (tl == 2) {
            n = NewNode(pool, 0x3e0);
            if (!n) return 0;
            PairHead(n, pool, lbl_803736A8, 3, hi, lo);
            if (!(F(unsigned, n, 0x20) & lbl_80407018)) {
                char* pa = F(char*, F(char*, n, 0x18), 0x24);
                char* pb = F(char*, F(char*, n, 0x1c), 0x24);
                PORT_TEMP0(Vec3f, d);
                d.x = F(float, pa, 0) - F(float, pb, 0);
                d.y = F(float, pa, 4) - F(float, pb, 4);
                d.z = F(float, pa, 8) - F(float, pb, 8);
                PORT_TEMP0(Vec3f, sq);
                sq.x = d.x * d.x; sq.y = d.y * d.y; sq.z = d.z * d.z;
                float r = F(float, F(char*, n, 0x18), 0x1c) + F(float, F(char*, n, 0x1c), 0x1c);
                float r2 = r * r;
                float s = sq.x + sq.y + sq.z;
                F(unsigned, n, 0x20) = F(unsigned, n, 0x20) | lbl_80407018;
                F(int, n, 0x24) = OLt(s, r2);
            }
            if (F(int, n, 0x24)) {
                if (fn_8022961C(n)) return n;
            }
            PoolDelete(n);
        }
        return 0;
    case 3:
        if (tl == 0) {
            n = NewNode(pool, 0x80);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FE90, 5, hi, lo);
            SubRecs(n, pool);
            if (!(F(unsigned, n, 0x20) & lbl_80406F9C)) fn_802198D0(n);
            if (F(int, n, 0x24)) return n;
            PoolDelete(n);
        } else if (tl == 1) {
            n = NewNode(pool, 0x7c);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FE00, 4, lo, hi);
            F(int, n, 0x58) = 0;
            if (!(F(unsigned, n, 0x20) & lbl_80406FDC)) fn_8022411C(n);
            if (F(int, n, 0x24)) return n;
            PoolDelete(n);
        } else if (tl == 2) {
            n = NewNode(pool, 0x28);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FEF0, 6, hi, lo);
            if (fn_8021912C(n)) return n;
            PoolDelete(n);
        } else if (tl == 3) {
            n = NewNode(pool, 0x28);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FF08, 7, hi, lo);
            if (!(F(unsigned, n, 0x20) & lbl_80406F94)) {
                F(int, n, 0x24) = 0;
                F(unsigned, n, 0x20) = F(unsigned, n, 0x20) | lbl_80406F94;
                char* x = F(char*, n, 0x18);
                char* y = F(char*, n, 0x1c);
                int ov = 0;
                if (!(F(float, x, 4) > F(float, y, 0x10)) && !(F(float, x, 0x10) < F(float, y, 4)) &&
                    !(F(float, x, 8) > F(float, y, 0x14)) && !(F(float, x, 0x14) < F(float, y, 8)) &&
                    !(F(float, x, 0xc) > F(float, y, 0x18)))
                    ov = OGe(F(float, x, 0x18), F(float, y, 0xc));
                F(int, n, 0x24) = ov;
            }
            if (F(int, n, 0x24)) return n;
            PoolDelete(n);
        }
        return 0;
    case 4:
        if (tl == 0) {
            n = NewNode(pool, 0x80);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FDA0, 9, hi, lo);
            SubRecs(n, pool);
            if (!(F(unsigned, n, 0x20) & lbl_80407050)) fn_802334F4(n);
            if (F(int, n, 0x24)) return n;
            PoolDelete(n);
        } else if (tl == 1) {
            n = NewNode(pool, 0x8c);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FDE8, 8, lo, hi);
            F(int, n, 0x68) = 0;
            if (!(F(unsigned, n, 0x20) & lbl_80406FFC)) fn_8022615C(n);
            if (F(int, n, 0x24)) return n;
            PoolDelete(n);
        } else if (tl == 2) {
            n = NewNode(pool, 0x3c);
            if (!n) return 0;
            PairHead(n, pool, lbl_8037FD88, 10, hi, lo);
            if (!(F(unsigned, n, 0x20) & lbl_80407048)) {
                char* x = F(char*, n, 0x18);
                char* y = F(char*, n, 0x1c);
                char* p = F(char*, y, 0x24);
                PORT_TEMP0(Vec3f, d);
                d.x = F(float, x, 4) - F(float, p, 0);
                d.z = F(float, x, 0xc) - F(float, p, 8);
                d.y = F(float, x, 8) - F(float, p, 4);
                PORT_TEMP0(Vec3f, sq);
                sq.x = d.x * d.x; sq.z = d.z * d.z; sq.y = d.y * d.y;
                float r = F(float, F(char*, n, 0x18), 0x10) + F(float, F(char*, n, 0x1c), 0x1c);
                float r2 = r * r;
                float s = sq.x + sq.y + sq.z;
                F(unsigned, n, 0x20) = F(unsigned, n, 0x20) | lbl_80407048;
                F(int, n, 0x24) = OLt(s, r2);
            }
            if (F(int, n, 0x24)) {
                if (fn_80232E3C(n)) return n;
            }
            PoolDelete(n);
        }
        return 0;
    default:
        return 0;
    }
    return 0;
}
#endif
