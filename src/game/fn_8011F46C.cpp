#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5D1C[];
extern "C" M lbl_803C5D8C[];
extern "C" char* fn_8011F46C(char* p) { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x538); if (o) { int t = PORT_F(S32, o, 0); if ((t & lbl_803C5D1C[0].m) == lbl_803C5D1C[0].v) return o + 0x190; if ((t & lbl_803C5D8C[0].m) == lbl_803C5D8C[0].v) return PORT_F(GP(char), o, 0x98); } return 0; }
