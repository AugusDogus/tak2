#include "port/types.h"
extern "C" GP(char) gSound;
extern "C" void ts_PushInt(char*, int, int);
static inline bool On(char* g) { bool r = true; if (!PORT_F(S32, g, 0x14c)) r = false; return r; }
extern "C" void Sound__IsVoiceOverPlaying(char* p, int b) { char* g = gSound; int f = 0; int n = PORT_F(S32, g, 0x178); if (On(g) + n > 0) f = 1; ts_PushInt(p, b, f); }
