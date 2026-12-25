#include "port/types.h"
struct X1 { char d[0x10]; virtual ~X1(); };
struct X2 { char d[8]; virtual ~X2(); };
extern "C" S32 lbl_8040511C;
extern "C" GP(char) gAvatarSurfaceTypes;
extern "C" GP(X1) lbl_80406414;
extern "C" GP(X2) lbl_80406418;
extern "C" void fn_801CE098(char*, int);
extern "C" void fn_8011C9EC(char* p, int f) { if (PORT_F(GP(char), p, 0)) { delete[] PORT_F(GP(char), p, 0); PORT_F(S32, p, 0) = 0; } if (lbl_8040511C == 1) { if (gAvatarSurfaceTypes) fn_801CE098(gAvatarSurfaceTypes, 3); delete lbl_80406414; delete lbl_80406418; } if (--lbl_8040511C < 0) lbl_8040511C = 0; if (f & 1) operator delete(p); }
