#include "port/types.h"
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(U32 i) { return i < count ? players[i] : 0; } };
extern "C" Globals* gWorld;
extern "C" char gVoiceOver[];
extern "C" char lbl_80358680[];
extern "C" int ts_PopInt(char*, int);
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" void fn_8003371C(char*, char*, int);
extern "C" int strcasecmp(char*, char*);
extern "C" int fn_80146D00(char*, int);
extern "C" void Sound__PlayVoiceOverFlags(char* p, int i) { int k = ts_PopInt(p, i); S32 own; char* h = ts_PopString(p, i, &own); fn_8003371C(gVoiceOver, h, k); if (!strcasecmp(h, lbl_80358680)) fn_80146D00(gWorld->Get(0) + 0x115c, 0x16); if (own && h) delete[] h; }
