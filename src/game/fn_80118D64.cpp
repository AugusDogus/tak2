#include "port/types.h"
struct T { S32 w[9]; };
extern "C" T lbl_8035FD2C[];
extern "C" void fn_80118EA8(char*, T*, int, char*, int, int, int, int);
extern "C" void PlaySplatVoiceOver(char* p) { T t = lbl_8035FD2C[0]; fn_80118EA8(p, &t, 9, p + 0x6480, 0x28, 0xc, 0x604, 1); }
