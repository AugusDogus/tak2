// ppcdiff-run: --sane PPC_POKE=a1+0x638=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92000640
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92000988
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92001de4
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x9200183c
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92001a58
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x920014d0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x920024c0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92002634
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92001fb8
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92000ac8
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92000f9c
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x920010d4
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92001204
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x9200137c
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92001608
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000638=0x92001be4
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
// Index of the player's current ability component (+0x638 points at one of the embedded components); 0 when none
// or the default one at +0x640.
extern "C" int fn_8013D230(char* p)
{
    if (F(GP(char), p, 0x638) == p + 0x640) return 0;
    if (F(GP(char), p, 0x638) == p + 0x988) return 1;
    if (F(GP(char), p, 0x638) == p + 0xac8) return 2;
    if (F(GP(char), p, 0x638) == p + 0xf9c) return 3;
    if (F(GP(char), p, 0x638) == p + 0x10d4) return 4;
    if (F(GP(char), p, 0x638) == p + 0x1204) return 5;
    if (F(GP(char), p, 0x638) == p + 0x137c) return 6;
    if (F(GP(char), p, 0x638) == p + 0x1608) return 7;
    if (F(GP(char), p, 0x638) == p + 0x1de4) return 0xc;
    if (F(GP(char), p, 0x638) == p + 0x183c) return 8;
    if (F(GP(char), p, 0x638) == p + 0x1a58) return 9;
    if (F(GP(char), p, 0x638) == p + 0x1be4) return 0xa;
    if (F(GP(char), p, 0x638) == p + 0x14d0) return 0xb;
    if (F(GP(char), p, 0x638) == p + 0x1fb8) return 0xd;
    if (F(GP(char), p, 0x638) == p + 0x24c0) return 0xe;
    if (F(GP(char), p, 0x638) == p + 0x2634) return 0xf;
    return 0;
}
