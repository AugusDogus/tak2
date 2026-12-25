// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80264A80=0 PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_8030C594(void);
int fn_802648D4(void *, int, float);
int fn_8026491C(void *, int, float);
int fn_8026422C(void *, int, float);
int fn_80264274(void *, int, float);
int fn_802649BC(void *, int);
int fn_80264A80(void *, int);
void fn_8026A5CC(int, int);
int fn_8026410C(void *, int, void *);
int fn_8026419C(void *, int, void *);

void fn_80265FA8(void *arg0, void *arg1, void *arg2, int arg3) {
    void *vt;
    void *tgt;
    int r;
    int handle;
    int looping;
    int pick;
    void *pos;
    int has;
    void *vt2;
    void *vt3;
    void *vt4;

    if (PORT_F(S32, arg0, 0x24) == 0) {
        return;
    }
    r = fn_8030C594();
    pos = (char *) arg0 + 0x38;
    vt = PORT_F(GP(void), arg1, 0x60);
    r = r % PORT_FNAT(int, (void *), vt, 0xB4)((char *) arg1 + PORT_F(S16, vt, 0xB0));
    vt2 = PORT_F(GP(void), arg1, 0x60);
    pick = PORT_FNAT(int, (void *, int), vt2, 0xBC)((char *) arg1 + PORT_F(S16, vt2, 0xB8), r);
    tgt = PORT_F(GP(void), arg0, 0x34);
    vt3 = *(GP(void) *) tgt;
    if (PORT_FNAT(int, (void *, int, int, void *), vt3, 0x14)((char *) tgt + PORT_F(S16, vt3, 0x10), pick, arg3, pos) == 0) {
        has = (PORT_F(S32, arg0, 0x20) != 0);
        if (has != 0) {
            vt = PORT_F(GP(void), arg0, 0x28);
            PORT_FNAT(void, (void *), vt, 0x1C)((char *) arg0 + PORT_F(S16, vt, 0x18));
        }
        return;
    }
    vt = PORT_F(GP(void), arg2, 0x3C);
    handle = PORT_FNAT(int, (void *, void *), vt, 0x14)((char *) arg2 + PORT_F(S16, vt, 0x10), arg0);
    PORT_F(S32, arg0, 0x20) = handle;
    fn_802648D4(arg2, handle, PORT_F(F32, arg0, 0x50));
    fn_8026491C(arg2, PORT_F(S32, arg0, 0x20), PORT_F(F32, arg0, 0x54));
    fn_8026410C(arg2, PORT_F(S32, arg0, 0x20), pos);
    fn_8026419C(arg2, PORT_F(S32, arg0, 0x20), (char *) arg0 + 0x44);
    fn_8026422C(arg2, PORT_F(S32, arg0, 0x20), PORT_F(F32, arg0, 0x58));
    fn_80264274(arg2, PORT_F(S32, arg0, 0x20), PORT_F(F32, arg0, 0x5C));
    fn_802649BC(arg2, PORT_F(S32, arg0, 0x20));
    looping = fn_80264A80(arg2, PORT_F(S32, arg0, 0x20));
    if (looping == 0) {
        if (PORT_F(S32, arg0, 0x20) != 0) {
            fn_8026A5CC(PORT_F(S32, arg0, 0x20), 3);
        }
        PORT_F(S32, arg0, 0x20) = looping;
    }
}
}
