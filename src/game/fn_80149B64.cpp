#include "port/types.h"
extern "C" char gEvents[];
extern "C" F32 lbl_803634BC[];
extern "C" char* fn_802B7EE4(char*);
extern "C" char* TextureAnim__CreateForSet(char*);
extern "C" void TextureAnim__RefreshUvFlag(char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void CEventDispatcher_SendTo(char*, int, int, char*, char*);
extern "C" void fn_80149B64(char* p) { char* g = PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0x11c), 0x27c), 0x80); if (!PORT_F(GP(char), g, 0x90)) PORT_F(GP(char), g, 0x90) = TextureAnim__CreateForSet(fn_802B7EE4(p)); char* o = PORT_F(GP(char), p, 0); if (PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), o, 0x80), 0xf0), 0xa) != 0x3401) return; CAvatar_StartAnimation(o, 0x3402, 1, 0, 0, 1); char* e = PORT_F(GP(char), g, 0x90); if (e) { PORT_F(F32, e, 0x24) = lbl_803634BC[0]; TextureAnim__RefreshUvFlag(e); } CEventDispatcher_SendTo(gEvents, 0x2000c, 0, PORT_F(GP(char), p, 0), PORT_F(GP(char), PORT_F(GP(char), p, 0x11c), 0x27c)); }
