#include "port/types.h"
extern "C" char gVoiceOver[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" void fn_8003371C(char*, char*, int);
extern "C" void Sound__PlayVoiceOver(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); fn_8003371C(gVoiceOver, h, 0); if (own && h) delete[] h; }
