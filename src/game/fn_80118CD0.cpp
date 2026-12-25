#include "port/types.h"
struct T { S32 w[13]; };
extern "C" T lbl_8035FC8C[];
extern "C" void fn_80118EA8(char*, T*, int, char*, int, int, int, int);
extern "C" void PlayIdleVoiceOver(char* p) { T t = lbl_8035FC8C[0]; fn_80118EA8(p, &t, 0xd, p + 0x6440, 0x46, 0x10, 0x604, 1); }
