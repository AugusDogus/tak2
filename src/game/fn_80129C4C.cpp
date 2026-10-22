#include "port/types.h"
#include "game/vtab.h"
struct P8 { S32 a, b; };
struct V { char pad[4]; virtual void F(S32*); };
extern "C" P8 lbl_80360C20;
extern "C" P8 lbl_80360C28;
extern "C" void fn_8011F434(char*);
extern "C" void fn_80129C4C(char* p) { char* s = p + 0x508; PORT_F(GP(char), s, 8) = p; PORT_F(P8, s, 0xc) = lbl_80360C20; PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x3d8) = s; char* t = p + 0x520; PORT_F(P8, t, 0xc) = lbl_80360C28; PORT_F(GP(char), t, 8) = p; PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x3dc) = t; S32 z = 0; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3dc)->F(&z); fn_8011F434(p + 0x10); PORT_F(GP(char), p, 0xc) = p + 0x10; PORT_F(GP(char), p, 8) = p + 0x10; }
