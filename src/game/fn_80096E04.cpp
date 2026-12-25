#include "port/types.h"
extern "C" GP(char) gSound;
extern "C" void StreamQueue__Kill(char*);
static inline bool On(char* q) { bool r = true; if (!PORT_F(S32, q, 0x80)) r = false; return r; }
extern "C" void Sound__KillVoiceOver(void) { char* g = gSound; char* q = g + 0xcc; int n = PORT_F(S32, g, 0x178); if (On(q) + n > 0) StreamQueue__Kill(q); }
