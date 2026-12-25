#ifndef GAME_RAYQUERY_B_H
#define GAME_RAYQUERY_B_H
// Variant of RayQueryInit used by fn_8016670C: the query flag word at +0x14 ends as lbl_80405BC0 and
// the R flags get one more merge (lbl_80406FB4 under lbl_80406FD4). Needs game/rayquery.h first.
#ifndef TAK2_HOST
extern "C" { extern unsigned lbl_80406FB4; }
#else
#define lbl_80406FB4 (Ref<unsigned>(GM(0x80406FB4)))
#endif
#define RQF(T, p, off) (*(T*)((char*)(p) + (off)))
// Build a query for a ray from `start` along (0, dirY, 0). `extra` adds collision mask bits
// (Frog__ReactToHit passes kLayer10000000).
static inline void RayQueryInitB(RayQuery* rq, const Vec3f& start, float dirY, float zero, float one) {
    char* Q = (char*)rq;
    char* R = Q + 0x5c;
    RQF(int, Q, 0x00) = kClass_68000000[0];
    RQF(int, Q, 0x04) = kClass_68000000[1];
    RQF(int, Q, 0x08) = kClass_68000000[2];
    RQF(int, Q, 0x0c) = kClass_68000000[3];
    RQF(int, Q, 0x10) = kLayerNone;
    RQF(int, Q, 0x14) = kLayerAll;
    RQF(int, Q, 0x18) = kLayerNone;
    RQF(int, Q, 0x1c) = kLayerNone;
    RQF(int, Q, 0x20) = kLayerNone;
    RQF(int, Q, 0x24) = 1;
    RQF(int, Q, 0x28) = 0;
    RQF(int, Q, 0x2c) = 0;
    RQF(void*, Q, 0x30) = CStageEntity__vtable;
    RQF(void*, Q, 0x30) = CQuery__vtable;
    RQF(void*, Q, 0x38) = lbl_80344E68;
    RQF(int, Q, 0x3c) = 0;
    RQF(int, Q, 0x48) = 0;
    RQF(int, Q, 0x4c) = 0;
    RQF(int, Q, 0x50) = 0;
    RQF(int, Q, 0x54) = 0;
    RQF(int, Q, 0x58) = -1;
    RQF(int, Q, 0x10) |= kLayer20000000;
    RQF(int, Q, 0x40) = 0;
    RQF(int, Q, 0x44) = 0;
    RQF(int, Q, 0x24) = 1;
    RQF(int, Q, 0x28) = 0;
    unsigned fl = RqIns(RqIns(RqIns(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    RQF(int, Q, 0x34) = 0;
    RQF(void*, Q, 0x30) = lbl_80384B20;
    RQF(int, R, 0x00) = 1;
    RQF(float, R, 0x04) = zero;
    RQF(float, R, 0x08) = zero;
    RQF(float, R, 0x0c) = zero;
    RQF(float, R, 0x10) = one;
    RQF(float, R, 0x14) = zero;
    RQF(float, R, 0x18) = zero;
    RQF(float, R, 0x20) = zero;
    RQF(float, R, 0x24) = one;
    RQF(unsigned, R, 0x1c) = fl;
    RQF(int, R, 0x30) = 0;
    RQF(int, Q, 0x24) = 0;
    RQF(int, Q, 0x34) = 1;
    RQF(char*, Q, 0x2c) = R;
    RQF(char*, Q, 0x3c) = R;
    char* sh = RQF(char*, Q, 0x40);
    if (!sh) {
        RQF(int, Q, 0x28) = 0;
        RQF(int, Q, 0x24) = 0;
    } else if (RQF(int, sh, 0x18) > 1) {
        RQF(int, Q, 0x24) = 1;
    } else {
        RQF(int, Q, 0x24) = 0;
        if (RQF(int, sh, 0x18) == 1) RQF(int, Q, 0x28) = RQF(int, RQF(char*, sh, 0x20), 0x0);
        else RQF(int, Q, 0x28) = 0;
    }
    RQF(unsigned, R, 0x1c) = RqIns(RqIns(RqIns(RQF(unsigned, R, 0x1c), lbl_80406FBC, lbl_80406FD4),
                                         lbl_80406FAC, lbl_80406FD0), lbl_80406FC4, lbl_80406FD8);
    RQF(float, R, 0x08) = lbl_80405900;
    RQF(float, R, 0x24) = lbl_80405908;
    RQF(float, R, 0x04) = start.x;
    RQF(float, R, 0x08) = start.y;
    RQF(float, R, 0x0c) = start.z;
    RQF(float, R, 0x10) = zero;
    RQF(float, R, 0x14) = dirY;
    RQF(float, R, 0x18) = zero;
    RQF(float, R, 0x20) = zero;
    RQF(unsigned, R, 0x1c) = RqIns(RQF(unsigned, R, 0x1c), lbl_80406FB4, lbl_80406FD4);
    RQF(int, Q, 0x14) = lbl_80405BC0;
}

#undef RQF
#endif
