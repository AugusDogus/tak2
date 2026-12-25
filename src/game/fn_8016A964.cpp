#include "port/types.h"
extern "C" int fn_8011A730(char*);
extern "C" float fn_80182684(char*, int);
extern "C" void fn_8016AA0C(char*);
extern "C" void fn_8016A964(char* p, int id) {
    if (id != 0x1011b) return;
    if (!fn_8011A730(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8)))
        PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x5c) = 1;
    else {
        float t = PORT_F(F32, PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x34c), 0x98);
        if (!(fn_80182684(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x14) >= t))
            PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x5c) = 1;
        else
            fn_8016AA0C(p + 0xfc);
    }
}
// ppcdiff-run: PPC_ARGS=a2=0x1011b
// ppcdiff-run: PPC_ARGS=a2=0x1011b PPC_RET=fn_8011A730=0
// ppcdiff-run: PPC_ARGS=a2=0x1011b PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=100.0
// ppcdiff-run: PPC_ARGS=a2=0x1011b PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=-100.0
