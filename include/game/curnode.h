#ifndef GAME_CURNODE_H
#define GAME_CURNODE_H
#include "port/types.h"
// Current task node (lbl_80405F20) seen by fn_801BC144..fn_801BC1C4.
struct CurNode {
    GP(void) buf; GP(CurNode) prev; GP(CurNode) next;
    GFN(void, onExit, (CurNode*));   // +0xc
    S32 id; S32 pad3;            // id at +0x10
    S32 v;                      // +0x18
    char pad2[8];
    U32 w;                      // +0x24: top 2 bits 1 = float result, 2 = int result
    F32 f;                      // +0x28
    char ctx[1];                // +0x2c
};
#endif
