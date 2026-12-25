#include "port/types.h"
#include "math/vec.h"
extern "C" {
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
}
struct GroupList {
    GP(GP(S32)) data;
    S32 count, cap, grow, clearOnFree;
    GP(S32)& operator[](int i) { return data[i]; }
    void Remove(int k, int n = 1)
    {
        if (k < 0) k = count - 1;
        else if (k >= count) return;
        GP(S32)* at = data + k;
        int tail = count - (k + n);
        if (tail > 0) memmove(at, at + n, tail * sizeof(GP(S32)));
        count -= n;
        if (clearOnFree) memset(data + count, 0, n * sizeof(GP(S32)));
    }
};
extern "C" GroupList lbl_803C6080;                 // all groups
extern "C" void fn_800B627C(void*, int id)
{
    if (!lbl_803C6080.count) return;
    for (int i = 0; i < lbl_803C6080.count; i++) {
        if (*lbl_803C6080[i] == id) {
            lbl_803C6080.Remove(i);
            return;
        }
    }
}
