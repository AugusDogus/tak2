#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Str5 { char c[5]; };
struct Str9 { char c[9]; };
extern "C" Str5 lbl_803786FC[];          // "var\\"
extern "C" Str9 lbl_80378704[];          // "game.vap"
struct Config {
    S32 w[0x1d];                         // +0x00..+0x70
    Str5 varDir;                         // +0x74
    char pad79[0xb4 - 0x79];
    Str9 varFile;                        // +0xb4
    char padbd[0xf4 - 0xbd];
};
// Config defaults: zero everything, then the default values, variable directory and file.
extern "C" void fn_801AC37C(Config* c)
{
    memset(c, 0, 0xf4);
    S32* w = c->w;
    w[0x34 / 4] = 500;
    w[0x54 / 4] = 200;
    w[0x50 / 4] = 2;
    w[0x14 / 4] = 1;
    w[0x58 / 4] = 0x20;
    w[0x60 / 4] = 250;
    w[0x68 / 4] = 100;
    w[0x6c / 4] = 16;
    w[0x20 / 4] = 10;
    w[0x24 / 4] = 1000;
    w[0x30 / 4] = 0;
    w[0x28 / 4] = 0x1800000;
    w[0x00 / 4] = 1;
    w[0x1c / 4] = 0;
    w[0x04 / 4] = 16;
    w[0x08 / 4] = 16;
    w[0x0c / 4] = 1;
    w[0x10 / 4] = 0;
    w[0x18 / 4] = 0;
    w[0x38 / 4] = 250;
    w[0x3c / 4] = 250;
    w[0x40 / 4] = 0;
    w[0x44 / 4] = 0;
    w[0x48 / 4] = 100;
    w[0x4c / 4] = 10;
    w[0x5c / 4] = 100;
    w[0x64 / 4] = 10;
    w[0x70 / 4] = 0;
    w[0x2c / 4] = 0;
    c->varDir = lbl_803786FC[0];
    c->varFile = lbl_80378704[0];
}
