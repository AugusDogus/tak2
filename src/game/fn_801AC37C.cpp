#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
extern "C" char* strcpy(char*, const char*);
#endif
struct Config {
    S32 x00;
    S32 x04;
    S32 x08;
    S32 x0c;
    S32 x10;
    S32 x14;
    S32 x18;
    S32 x1c;
    S32 x20;
    S32 x24;
    S32 x28;
    S32 x2c;
    S32 x30;
    S32 x34;
    S32 x38;
    S32 x3c;
    S32 x40;
    S32 x44;
    S32 x48;
    S32 x4c;
    S32 x50;
    S32 x54;
    S32 x58;
    S32 x5c;
    S32 x60;
    S32 x64;
    S32 x68;
    S32 x6c;
    S32 x70;
    char varDir[0x40];                   // +0x74
    char varFile[0x40];                  // +0xb4
    void SetCount(int n, int size) { x54 = size; x50 = n; }
};
// Config defaults: zero everything, then the default values, variable directory and file.
extern "C" void fn_801AC37C(Config* c)
{
    memset(c, 0, 0xf4);
    c->x00 = 1;
    c->x1c = 0;
    c->x04 = 16;
    c->x08 = 16;
    c->x0c = 1;
    c->x10 = 0;
    c->x18 = 0;
    c->x14 = 1;
    c->x38 = 250;
    c->x3c = 250;
    c->x40 = 0;
    c->x44 = 0;
    c->x34 = 500;
    c->x48 = 100;
    c->x4c = 10;
    c->x5c = 100;
    c->x64 = 10;
    c->x70 = 0;
    c->SetCount(2, 200);
    c->x58 = 32;
    c->x60 = 250;
    c->x68 = 100;
    c->x2c = 0;
    c->x6c = 16;
    c->x20 = 10;
    c->x24 = 1000;
    c->x30 = 0;
    c->x28 = 0x1800000;
    strcpy(c->varDir, "var\\");
    strcpy(c->varFile, "game.vap");
}
