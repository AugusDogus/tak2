#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Color { unsigned char r, g, b, a; };
struct Cell {
    S32 z0[2], z1[2], z2[2];
    S32 arr[2][6];
    S32 e;
    char pad[0xe0 - 0x4c];
    Cell()
    {
        for (int i = 0; i < 2; i++) {
            z0[i] = 0;
            z1[i] = 0;
            z2[i] = 0;
            for (int j = 0; j < 6; j++)
                arr[i][j] = 0;
        }
        e = 0;
    }
};
extern "C" {
void* memset(void*, int, ...);
extern const F32 lbl_8038A040[];
extern const F32 lbl_8038A044[];
char* fn_80308024(void*, int, int);
void fn_802C0C28(void*, int, int, S32*);  // in a4=8
void fn_802C0C7C(void*);
void fn_802BDD70(void*, int, int, int, int, int, int, int);
void fn_802BDD68(void*, void*);
void fn_802BDA0C(void*, S16*, int);
int fn_802E42DC(void*, int, int);
int fn_802E4618(void*, int, int);
void fn_802E49BC(void*, Color*);  // in a2=1
void fn_802E4A30(void*);
void fn_802C0E3C(void*);
}
extern "C" int fn_802E0DF4(char* o, int W, int H, int flag, int fB, int fC, int a7, int a8, Color* col, float cx, float cy)
{
    if (!F(int, o, 0x11c) || W <= 1 || H <= 1)
        return 0;
    F(int, o, 0xd0) = flag;
    if (flag)
        F(int, o, 0x364) = 1;
    float dx = cx / (float)(W - 1);
    int n = W * H;
    float dy = cy / (float)(H - 1);
    F(int, o, 0x94) = W;
    F(int, o, 0x98) = H;
    F(float, o, 0x9c) = dx;
    F(float, o, 0xa0) = dy;
    F(float, o, 0xa8) = lbl_8038A040[0] / dy;
    F(float, o, 0xa4) = lbl_8038A040[0] / dx;
    Cell* cells = new Cell[n];
    F(Cell*, o, 0x90) = cells;
    for (int i = 0; i < F(int, o, 0x94) * F(int, o, 0x98); i++) {
        char* c = F(char*, o, 0x90) + i * 0xe0;
        F(float, c, 0xc4) = lbl_8038A044[0];
        F(float, c, 0xc8) = lbl_8038A044[0];
        F(float, c, 0xcc) = lbl_8038A044[0];
    }
    if (!F(int, o, 0x90))
        return 0;
    char* mesh = o + 0xac;
    char* prim = o + 0xb0;
    int loc[8];
    if (fB) {
        for (int y = 0; y < F(int, o, 0x98); y++) {
            char* a = fn_80308024(o, 0, y);
            char* b = fn_80308024(o, F(int, o, 0x94) - 1, y);
            F(unsigned, a, 0x48) = F(unsigned, a, 0x48) | 1;
            F(unsigned, b, 0x48) = F(unsigned, b, 0x48) | 1;
        }
        for (int x = 1; x < F(int, o, 0x94) - 1; x++) {
            char* a = fn_80308024(o, x, 0);
            char* b = fn_80308024(o, x, F(int, o, 0x98) - 1);
            F(unsigned, a, 0x48) = F(unsigned, a, 0x48) | 1;
            F(unsigned, b, 0x48) = F(unsigned, b, 0x48) | 1;
        }
    }
    memset(loc, 0, 0x20);
    for (int k = 0; k < 8; k++)
        if (F(int, o, 0x120) > k)
            loc[k] = 2;
    fn_802C0C28(mesh, F(int, o, 0x98) * F(int, o, 0x94), 1, loc);
    fn_802C0C7C(mesh);
    for (int k = 0; k < F(int, o, 0x120); k++) {
        char* e = F(char*, o, 0x11c) + k * 0x28;
        fn_802BDD70(prim, k, F(short, e, 6), F(unsigned char, e, 8), F(unsigned char, e, 0xa), F(unsigned char, e, 0xb),
            F(unsigned char, e, 0xc), F(unsigned char, e, 9));
    }
    for (int x = 0; x < F(int, o, 0x94); x++) {
        for (int y = 0; y < F(int, o, 0x98); y++) {
            for (int j = 0; j < F(int, o, 0x120); j++) {
                char* m = F(char*, o, 0xac);
                int idx = (x + y * F(int, o, 0x94)) * F(int, m, 0x24) + F(int, m + 0x44, j * 4);
                F(float, F(char*, m, 0x2c), idx) = lbl_8038A044[0];
                F(float, F(char*, m, 0x2c) + idx, 4) = lbl_8038A044[0];
            }
        }
    }
    fn_802BDD68(prim, mesh);
    S16* tmp = (S16*)new char[F(int, o, 0x94) * 4];
    if (F(int, o, 0x98) - 1 > 0) {
        int y = 0;
        do {
            int Wd = F(int, o, 0x94);
            for (int x = 0; x < Wd; x++) {
                tmp[x * 2] = (short)(x + y * Wd);
                tmp[x * 2 + 1] = (short)(x + (y + 1) * Wd);
            }
            fn_802BDA0C(prim, tmp, (F(int, o, 0x94) & 0x7fff) << 1);
            y++;
        } while (y < F(int, o, 0x98) - 1);
    }
    if (tmp)
        delete[] tmp;
    int ok = 1;
    if (F(int, o, 0x94) - 1 > 0) {
        int x = 0;
        do {
            int nx = x + 1;
            if (fn_802E42DC(o, x, nx) == 0)
                ok = 0;
            x = nx;
        } while (x < F(int, o, 0x94) - 1 && ok);
    }
    if (!ok) {
        if (F(char*, o, 0x90))
            delete[] F(char*, o, 0x90);
        F(int, o, 0x90) = ok;
        return 0;
    }
    if (!fn_802E4618(o, a7, a8))
        return 0;
    Color c;
    *(S32*)&c = 0xff000000;
    c.a = 0xff;
    c.r = 0xff;
    c.g = 0xff;
    if (!col)
        col = &c;
    if (fC || F(int, o, 0x36c))
        fn_802E49BC(o, col);
    fn_802E4A30(o);
    float v[4];
    v[3] = F(float, o, 0xa0) * (float)(F(int, o, 0x98) - 1);
    v[2] = F(float, o, 0x9c) * (float)(F(int, o, 0x94) - 1);
    v[0] = lbl_8038A044[0];
    v[1] = lbl_8038A044[0];
    S32* vi = (S32*)v;
    vi[0] = vi[0] + 1;
    vi[1] = vi[1] + 1;
    vi[2] = vi[2] - 1;
    vi[3] = vi[3] - 1;
    F(int, o, 0x37c) = 1;
    F(float, o, 0x380) = v[0];
    F(float, o, 0x38c) = v[3];
    F(float, o, 0x384) = v[1];
    F(float, o, 0x388) = v[2];
    F(int, o, 0x390) = F(int, o, 0x8c) + 0x60;
    fn_802C0E3C(mesh);
    return 1;
}
