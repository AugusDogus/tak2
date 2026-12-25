#include "port/types.h"
struct E { S32 f0, f4, f8, fc; };
struct O { S32 n; char pad[8]; GP(E) e; S32 i10; };
extern "C" {
extern char lbl_80380F5C[];
extern char lbl_80380F90[];
extern char lbl_80380F9C[];
extern char lbl_80380FA8[];
extern char lbl_80380FB4[];
extern char lbl_80380FC0[];
extern char lbl_80380FCC[];
int sprintf(char*, ...);
char* strcat(char*, char*);
}
extern "C" char* SurfaceType__FormatRow(O* o, int i, char* buf, int size) {
    buf[0] = 0;
    if (o->e && i >= 0 && i < o->n) {
        int room = size - o->i10;
        if (room - 1 >= 0) {
            sprintf(buf, lbl_80380F5C, o->i10, o->e[i].f0);
            room -= 0xb;
            if (room >= 0) {
                if (!o->e[i].f4) strcat(buf, lbl_80380F90);
                else strcat(buf, lbl_80380F9C);
                room -= 0xa;
                if (room >= 0) {
                    if (o->e[i].f8) strcat(buf, lbl_80380FA8);
                    else strcat(buf, lbl_80380FB4);
                    if (room - 0xa >= 0) {
                        if (o->e[i].fc) strcat(buf, lbl_80380FC0);
                        else strcat(buf, lbl_80380FCC);
                    }
                }
            }
        }
    }
    return buf;
}
