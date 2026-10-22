#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Con { char pad[8]; VS1(a) virtual void Begin(); virtual void Dirty(int, int, int); };
extern "C" {
extern GP(Con) lbl_80405914;
extern char lbl_80384F44[];
char* fn_802C644C(void*, int, int);
int fn_802C60C0(void*, int);
}
extern "C" int fn_802C5B94(char* o, const char* s, int wrap, int attr)
{
    if (F(int, o, 0x74) == 0)
        return 0;
    int rows = F(int, o, 0x64) - 1;
    int left = F(int, o, 0x58);
    int right = F(int, o, 0x60);
    if (lbl_80405914)
        lbl_80405914->Begin();
    int pcol = F(int, o, 0x68);
    int prow = F(int, o, 0x6c);
    while (*s) {
        int c = (signed char)*s;
        if (c == 0xd) {
            F(int, o, 0x68) = left;
        } else if (c == 0xa) {
            int row = F(int, o, 0x6c);
            F(int, o, 0x68) = left;
            if (row == rows) {
                if (!fn_802C60C0(o, 1))
                    break;
            } else
                F(int, o, 0x6c) = row + 1;
        } else if (c == 9) {
            int n = 1;
            if (0 < F(int, o, 0x78) && F(int, o, 0x68) < right) {
                for (;;) {
                    char* cell = fn_802C644C(o, F(int, o, 0x68), F(int, o, 0x6c));
                    cell[0] = lbl_80384F44[0];
                    cell[1] = (signed char)attr;
                    F(int, o, 0x68) = F(int, o, 0x68) + 1;
                    if (F(int, o, 0x68) == right && wrap) {
                        int row = F(int, o, 0x6c);
                        F(int, o, 0x68) = left;
                        int r;
                        if (row == rows)
                            r = fn_802C60C0(o, 1);
                        else {
                            F(int, o, 0x6c) = row + 1;
                            r = 1;
                        }
                        if (!r)
                            break;
                    }
                    int t = n;
                    n++;
                    if (t >= F(int, o, 0x78))
                        break;
                    if (F(int, o, 0x68) >= right)
                        break;
                }
            }
        } else {
            if (F(int, o, 0x68) < right) {
                char* cell = fn_802C644C(o, F(int, o, 0x68), F(int, o, 0x6c));
                cell[0] = *s;
                cell[1] = (signed char)attr;
                F(int, o, 0x68) = F(int, o, 0x68) + 1;
                if (F(int, o, 0x68) == right && wrap) {
                    int row = F(int, o, 0x6c);
                    F(int, o, 0x68) = left;
                    int r;
                    if (row == rows)
                        r = fn_802C60C0(o, 1);
                    else {
                        F(int, o, 0x6c) = row + 1;
                        r = 1;
                    }
                    if (!r)
                        break;
                }
            }
        }
        s++;
    }
    int row = F(int, o, 0x6c);
    if (prow == row) {
        if (lbl_80405914)
            lbl_80405914->Dirty(pcol, row, F(int, o, 0x68));
    } else {
        if (lbl_80405914)
            lbl_80405914->Dirty(0, prow, 0x50);
    }
    return 1;
}
