#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS8(b) VS1(c) virtual int F(U32*); };
extern "C" U32 lbl_803C5D3C[];
extern "C" U32 lbl_803C5DEC[];
extern "C" int fn_80143CD8(char*, U32*);
extern "C" int fn_80153C34(char*, U32*);
extern "C" int fn_8011425C(char* p, U32* id) { if (PORT_F(S32, p, 0x210) > 2) return 0; if ((*id & lbl_803C5D3C[1]) == lbl_803C5D3C[0]) { int s = PORT_F(S32, p, 0x32c); if (s == 0xb || s == 7) return fn_80143CD8(p + 0x156c, id); } if ((*id & lbl_803C5DEC[1]) == lbl_803C5DEC[0]) { int s = PORT_F(S32, p, 0x32c); if (s == 0xb || s == 7) return fn_80153C34(p + 0x17c4, id); } return PORT_F(GP(V), p, 0x408)->F(id); }
