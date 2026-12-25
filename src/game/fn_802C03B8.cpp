// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
unsigned short fn_802B874C(void);
unsigned short fn_802B871C(void);
unsigned short fn_802B8728(void);
char * TexBind__FindBlock(char *, unsigned int);
void GXCopyTex(int, int);
void GXPixModeSync(void);
void GXSetTexCopyDst(int, int, int, int);
void GXSetTexCopySrc(int, int, int, int);
extern GP(char) gGfxState244;
extern U16 lbl_804060BC;

void TexBind__CopyFramebuffer(void) {
    char *temp_r9;
    char *temp_r30;
    unsigned short var_r31;
    char *temp_r3;
    char *var_r0;
    char *var_r31_2;

    temp_r30 = gGfxState244;
    var_r31 = lbl_804060BC;
    if (fn_802B874C() != 0) {
        fn_802B871C();
        if ((int) var_r31 == fn_802B8728()) {
            var_r31 = fn_802B871C();
        }
    }
    temp_r3 = TexBind__FindBlock(temp_r30, (unsigned int) var_r31);
    if (temp_r3 == 0) {
        var_r31_2 = 0;
    } else {
        temp_r9 = PORT_F(GP(char), temp_r3, 4);
        if (temp_r9 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = temp_r9 + ((var_r31 - PORT_F(U16, temp_r3, 0)) * 0xA8);
        }
        var_r31_2 = var_r0;
    }
    GXSetTexCopySrc(0, 0, (int) PORT_F(U16, var_r31_2, 0x9C), (int) PORT_F(U16, var_r31_2, 0x9E));
    GXSetTexCopyDst((int) PORT_F(U16, var_r31_2, 0x9C), (int) PORT_F(U16, var_r31_2, 0x9E), 4, 0);
    GXCopyTex(PORT_F(S32, var_r31_2, 0), 0);
    GXPixModeSync();
}
}
