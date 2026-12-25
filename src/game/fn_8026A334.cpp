#include "port/types.h"
#include "game/array.h"
struct PArr {
    GP(GP(char)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
    PArr(int n, int g) {
        data = (GP(char)*)new char[n * 4];
        count = 0;
        cap = n;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
    int Add(char* const& v) {
        int n = count;
        if (n == cap) {
            int oldSize = n * 4;
            int newSize = (n + grow) * 4;
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* d = data;
        GP(char)* at = d + n;
        int tail = count - n;
        if (tail) memmove(at + 1, at, tail * 4);
        d[n] = v;
        count++;
        return 1;
    }
};
struct Pool {
    GP(char) head;
    S32 n;
    GP(PArr) blocks;
    S32 pad;
    Pool(int count, int grow) {
        n = count;
        head = 0;
        pad = 0;
        blocks = new PArr(count, grow);
    }
};
extern "C" {
extern GP(Pool) lbl_804057A8;
}
extern "C" void fn_8026A334(int unused)
{
    Pool* p = new Pool(8, 4);
    char* blk = new char[0x400];
    if (blk) {
        PArr* arr = p->blocks;
        if (arr->Add(blk)) {
            char* first;
            char* last;
            char* n = blk;
            for (int i = 0; i < 0x100; i++) {
                if (i == 0) first = n;
                if (i == 0xff) last = n;
                *(GP(char)*)n = n + 4;
                n += 4;
            }
            *(GP(char)*)last = p->head;
            p->head = first;
        }
    }
    lbl_804057A8 = p;
}
