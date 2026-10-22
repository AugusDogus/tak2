// ppcdiff-sweep: poke=a1+0x11c PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x11c=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x11c=2 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x11c=2 PPC_RET=fn_80054FD4=1
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern GP(char) lbl_80404EDC;
extern const F32 lbl_80406F68;   // pi
extern const F32 lbl_80406F6C;   // 2 pi
extern const F32 lbl_80406F88;   // pi / 180
extern char lbl_803647CC[];        // "cutCATAP"
extern char lbl_803647D8[];        // "brcatap"
void fn_8010F194(void*, void*);
void fn_8011BC54(void*, void*, int, float);
void fn_801187FC(void*, int, int, int, int, int);
int fn_80054FD4(void*, const char*);
void fn_80055000(void*, const char*, int);
void fn_8003AEE4(void*, const char*, int, int, int);
void fn_8029D624(void*, int);
float fn_8018C24C(float, float);   // atan2f
int fn_80214620(void*, int);
char* fn_8021467C(void*, int);
void fn_800FC350(void*);
}
static inline void Zero3(char* v)
{
    PORT_F(F32, v, 0) = 0.0f;
    PORT_F(F32, v, 8) = 0.0f;
    PORT_F(F32, v, 4) = 0.0f;
}
static inline void Copy3(char* d, char* s)
{
    int a = PORT_F(S32, s, 0), b = PORT_F(S32, s, 4), c = PORT_F(S32, s, 8);
    PORT_F(S32, d, 0) = a;
    PORT_F(S32, d, 8) = c;
    PORT_F(S32, d, 4) = b;
}
// catapult ride state: enter
extern "C" void fn_80157C2C(char* s)
{
    fn_8010F194(PORT_F(char*, s, 0), 0);
    Zero3(PORT_F(char*, s, 0) + 0x64);
    PORT_F(S32, s, 0x118) = 0;
    PORT_F(F32, s, 0x124) = 0.0f;
    char* an = PORT_F(char*, PORT_F(char*, s, 0), 0x5bf8);
    char* cur = PORT_F(char*, an, 0x1b8);
    if (cur != 0)
        fn_8011BC54(an, cur, 0, 1.0f);
    int started = 0;
    switch (PORT_F(S32, s, 0x11c)) {
    case 1:
        fn_801187FC(PORT_F(char*, s, 0), 0x100, 1, 1, 0, 1);
        break;
    case 2: {
        char* g = lbl_80404EDC;
        if (PORT_F(S32, g, 0x118) == 1 && (PORT_F(S32, PORT_F(char*, PORT_F(char*, s, 0x114), 0x80), 0x104) & 0x100)
            && fn_80054FD4(g + 0x15c, lbl_803647CC) != 1) {
            fn_80055000(lbl_80404EDC + 0x15c, lbl_803647CC, 1);
            fn_8003AEE4(PORT_F(char*, lbl_80404EDC, 0x54a0), lbl_803647D8, 0, 0, 1);
            PORT_F(S32, s, 0x11c) = 0;
            break;
        }
        fn_801187FC(PORT_F(char*, s, 0), 0x4600, 1, 1, 0, 1);
        started = 1;
        fn_8029D624(PORT_F(char*, PORT_F(char*, s, 0), 0x80), 0);
        char* c = PORT_F(char*, PORT_F(char*, s, 0), 0x5bc4);
        float x = -PORT_F(F32, c, 0x6c);
        float y = -PORT_F(F32, c, 0x64);
        float yaw;
        if (x == 0.0f) {
            if (y == 0.0f)
                yaw = 0.0f;
            else if (OLe(y, 0.0f))
                yaw = -lbl_80406F68 * 0.5f;
            else
                yaw = lbl_80406F68 * 0.5f;
        } else
            yaw = fn_8018C24C(y, x);
        char* t = PORT_F(char*, s, 0x114);
        float d = PORT_F(F32, t, 0x2a4) - yaw;
        if (!(OLe(d, 1000.0f) && OGe(d, -1000.0f)))
            d = 0.0f;
        float pi = lbl_80406F68;
        float deg = lbl_80406F88;
        if (!OGe(d, -pi)) {
            do {
                d += lbl_80406F6C;
            } while (OLt(d, -pi));
        }
        if (!OLe(d, pi)) {
            do {
                d -= lbl_80406F6C;
            } while (OGt(d, pi));
        }
        float lim = deg * 30.0f;
        float a = d;
        if (a < 0.0f)
            a = -a;
        if (!OGe(a, lim)) {
            float base = PORT_F(F32, t, 0x2a4);
            if (OLe(d, 0.0f))
                yaw = deg * -30.0f + base;
            else
                yaw = base + lim;
        }
        PORT_F(F32, PORT_F(char*, s, 0), 0x36c) = yaw;
        c = PORT_F(char*, PORT_F(char*, s, 0), 0x5bc4);
        if (fn_80214620(c + 0x70, 10)) {
            PORT_F(F32, c, 0x8c) = 0.0f;
            if (PORT_F(S32, c, 0x84)) {
                PORT_F(F32, c, 0x8c) = PORT_F(F32, c, 0x88);
                Copy3(c + 0x94, c + 0x40);
                for (int i = 0; i < 9; i++)
                    PORT_F(F32, c + 0xa0, i * 4) = PORT_F(F32, c + 0x4c, i * 4);
            }
        }
        fn_800FC350(fn_8021467C(PORT_F(char*, PORT_F(char*, s, 0), 0x5bc4) + 0x70, 10));
        break;
    }
    case 3:
        fn_801187FC(PORT_F(char*, s, 0), 0x4700, 1, 1, 0, 1);
        started = 1;
        fn_8029D624(PORT_F(char*, PORT_F(char*, s, 0), 0x80), 0);
        break;
    case 4:
        fn_801187FC(PORT_F(char*, s, 0), 0x4701, 1, 1, 0, 1);
        started = 1;
        fn_8029D624(PORT_F(char*, PORT_F(char*, s, 0), 0x80), 0);
        break;
    }
    if (started) {
        PORT_F(S32, PORT_F(char*, s, 0xf0), 0x27f4) = 5;
        PORT_F(S32, PORT_F(char*, s, 0xf0), 0x27e4) = 4;
        Copy3(PORT_F(char*, s, 0) + 0x34, PORT_F(char*, s, 0x114) + 0x34);
        Copy3(PORT_F(char*, s, 0xf0) + 0x2844, PORT_F(char*, s, 0) + 0x34);
        PORT_F(F32, PORT_F(char*, s, 0), 0x36c) = PORT_F(F32, PORT_F(char*, s, 0x114), 0x2a4);
        Zero3(PORT_F(char*, s, 0) + 0x64);
        Zero3(PORT_F(char*, s, 0) + 0x70);
    }
}
