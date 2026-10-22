#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS5(a) virtual void F(int); };
extern "C" F32 lbl_8035F1CC[]; extern "C" F32 lbl_8035F1D0[]; extern "C" F32 lbl_8035F1D4[];
extern "C" F32 lbl_80405710;
extern "C" float fn_80211868(char*, float); extern "C" float fn_80211878(char*, float); extern "C" void fn_802118D4(char*, float); extern "C" void fn_80101194(char*, int); extern "C" void fn_80100F3C(char*, float);
extern "C" void fn_801011E4(char* p, int m) { if (m == PORT_F(S32, p, 0x158)) return; if (m == 0) { fn_80211868(p, PORT_F(F32, p, 0x16c)); fn_80211878(p, PORT_F(F32, p, 0x170)); fn_802118D4(p, lbl_8035F1CC[0]); ((V*)p)->F(0); fn_80101194(p, 0); PORT_F(S32, p, 0x158) = m; } else { float d = lbl_80405710 + lbl_80405710; PORT_F(F32, p, 0x170) = fn_80211878(p, lbl_8035F1D0[0]); PORT_F(F32, p, 0x16c) = fn_80211868(p, d); fn_802118D4(p, lbl_8035F1D4[0]); ((V*)p)->F(0); fn_80100F3C(p, lbl_8035F1D0[0]); fn_80101194(p, 1); PORT_F(S32, p, 0x158) = 1; } }
