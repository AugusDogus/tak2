#ifndef GAME_BOXGATHER_H
#define GAME_BOXGATHER_H
// Box query helpers shared by the object gather functions (copied from fn_80250C5C): cast the prepared box query and copy the ids
// of the objects found (result node +0x14 -> chain via +0x28 -> chain via +0x28, id at +0x18) into a fixed array, then destroy the query.
// Needs port/types.h, game/rayquery.h, game/segquery.h and the F() macro. Users pass arr, its buffer and the query BY ADDRESS to game
// code: declare them with PORT_TEMP0 (PArr, PBuf50, RayQuery) so they live in guest memory on the host.
struct PArr { S32 pad; S32 n; S32 cap; GP(S32) data; };
struct PBuf50 { S32 w[50]; };   // the fixed id buffer behind PArr::data
extern "C" void fn_80183B80(void*, int);
static inline void BoxCollect(RayQuery* bq, PArr& arr) {
    char* n = SegQueryCast(bq);
    if (n) {
        for (char* e = F(char*, n, 0x14); e; e = F(char*, e, 0x28)) {
            for (char* x = F(char*, e, 0x1c); x; x = F(char*, x, 0x28)) {
                if (arr.n >= arr.cap) goto done;
                arr.data[arr.n++] = F(int, x, 0x18);
            }
        }
    }
done:
    fn_80183B80(bq, 2);
}
// The pool-backed box query initialiser (everything up to the shape's pool mark / exclusion setup).
static inline void BoxQueryInit(RayQuery* bq) {
    char* Q = (char*)bq;
    char* R = Q + 0x5c;
    F(int, Q, 0x00) = lbl_803C5CBC[0];
    F(int, Q, 0x04) = lbl_803C5CBC[1];
    F(int, Q, 0x08) = lbl_803C5CBC[2];
    F(int, Q, 0x0c) = lbl_803C5CBC[3];
    F(int, Q, 0x10) = kLayerNone;
    F(int, Q, 0x14) = kLayerAll;
    F(int, Q, 0x18) = kLayerNone;
    F(int, Q, 0x1c) = kLayerNone;
    F(int, Q, 0x20) = kLayerNone;
    F(int, Q, 0x24) = 1;
    F(int, Q, 0x28) = 0;
    F(int, Q, 0x2c) = 0;
    F(void*, Q, 0x30) = CStageEntity__vtable;
    F(void*, Q, 0x30) = CQuery__vtable;
    F(void*, Q, 0x38) = lbl_80344E68;
    F(int, Q, 0x3c) = 0;
    F(int, Q, 0x48) = 0;
    F(int, Q, 0x4c) = 0;
    F(int, Q, 0x50) = 0;
    F(int, Q, 0x54) = 0;
    F(int, Q, 0x58) = -1;
    F(int, Q, 0x10) |= kLayer20000000;
    F(int, Q, 0x40) = 0;
    F(int, Q, 0x44) = 0;
    F(int, Q, 0x24) = 1;
    F(int, Q, 0x28) = 0;
    F(int, Q, 0x34) = 0;
    F(void*, Q, 0x30) = lbl_80368728;
    F(int, R, 0) = 3;
    F(int, Q, 0x34) = 1;
    F(char*, Q, 0x2c) = R;
    F(char*, Q, 0x3c) = R;
    char* sh = F(char*, Q, 0x40);
    if (!sh) {
        F(int, Q, 0x28) = 0;
        F(int, Q, 0x24) = 0;
    } else if (F(int, sh, 0x18) > 1) {
        F(int, Q, 0x24) = 1;
    } else {
        F(int, Q, 0x24) = 0;
        if (F(int, sh, 0x18) == 1) F(int, Q, 0x28) = F(int, F(char*, sh, 0x20), 0);
        else F(int, Q, 0x28) = 0;
    }
}
#endif
