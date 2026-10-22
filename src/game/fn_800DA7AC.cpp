#include "port/types.h"
struct E { GP(char) o; char pad[0x14]; };
struct Arr { GP(E) d; S32 n; S32 Count() { return n; } E& operator[](int i) { return d[i]; } };
extern "C" F32 lbl_8035D368[];
extern "C" F32 lbl_8035D36C[];
extern "C" const F32 lbl_8035D370[];
extern "C" S32 lbl_80405F88;
extern "C" float fn_801CDFCC(S32*, float, float);
extern "C" char* fn_800DA7AC(char* p, int m) { char* best = 0; for (int i = 0; i < ((Arr*)(p + 4))->Count(); i++) { if (PORT_F(S32, (*(Arr*)(p + 4))[i].o, 0x824) != m) continue; float r = fn_801CDFCC(&lbl_80405F88, lbl_8035D368[0], lbl_8035D36C[0]); if (best && !(r < lbl_8035D370[0])) continue; best = (*(Arr*)(p + 4))[i].o; } return best; }
