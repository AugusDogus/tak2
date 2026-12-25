// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* File__LoadToBuffer(char*, void*, S32*);
int fn_801AB5F4(char*, char*);
int MemFree(char*);
extern S32 lbl_803D5260[];
extern S32 lbl_8040564C;
extern S32 lbl_80405650;
}
extern "C" void GameApp__PlaybackRecordedFrameTime(char* p)
{
    if (PORT_F(S32, p, 0x10) == 2) {
        if (PORT_F(S32, p, 0x1c) == 0) {
            S32 size[2];
            char* data = File__LoadToBuffer(p + 0x24, p + 0x1c, size);
            PORT_F(GP(char), p, 0x14) = data;
            PORT_F(GP(char), p, 0x18) = data;
            lbl_8040564C = 1;
        }
        int n = fn_801AB5F4(p, PORT_F(GP(char), p, 0x18));
        int pos = PORT_F(S32, p, 0x20);
        char* cur = PORT_F(GP(char), p, 0x18);
        int newPos = pos + n;
        int end = PORT_F(S32, p, 0x1c);
        PORT_F(S32, p, 0x20) = newPos;
        char* next = cur + n;
        PORT_F(GP(char), p, 0x18) = next;
        int v = *(S32*)(cur + n);
        lbl_80405650 = v;
        PORT_F(GP(char), p, 0x18) = next + 4;
        PORT_F(S32, p, 0x20) = newPos + 4;
        if (newPos + 4 >= end || v == -1) {
            PORT_F(S32, p, 0x10) = 3;
            MemFree(PORT_F(GP(char), p, 0x14));
            lbl_8040564C = 0;
            lbl_80405650 = lbl_803D5260[0];
        }
    }
}
