// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_80279C40(int, float, int);
extern S32 lbl_803D6A08[];

void SecondaryModelSet__Update(void *arg0, float farg0) {
    int idx;
    int i;
    int off;
    int flag;
    char *ptr2;
    void *vt;
    void *obj;
    float dt = farg0;

    PORT_F(S32, arg0, 0x10) = 0;
    i = 0;
    if (i < PORT_F(S32, arg0, 4)) {
        off = 0;
        do {
            flag = 0;
            idx = i * 176;
            if ((PORT_F(S32, arg0, 0x10) != 0) || (fn_80279C40(*(S32 *)(PORT_PTR(char, off + PORT_F(S32, arg0, 0xC)) + 0x78), dt, !(unsigned)(*(S32 *)(*(GP(char) *)(PORT_PTR(char, off + PORT_F(S32, arg0, 0xC)) + 0x94) + 0xC) ^ lbl_803D6A08[35])) != 0)) {
                flag = 1;
            }
            i += 1;
            PORT_F(S32, arg0, 0x10) = flag;
            off += 176;
            ptr2 = PORT_PTR(char, idx + PORT_F(S32, arg0, 0xC));
            vt = *(GP(void) *)(ptr2 + 0x78);
            obj = *(GP(void) *)vt;
            PORT_FNAT(void, (void *, void *), obj, 0x24)((char *)vt + *(S16 *)((char *)obj + 0x20), ptr2);
        } while (i < PORT_F(S32, arg0, 4));
    }
}
}
