// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_801C04B8(char *, char *, char *, char *);
char *fn_802630E8(char *, char *, int);
char *fn_801BB8D8(int);
char *fn_80263604(char *, char *, char *, int);


char *fn_80261A90(char *arg0, char *arg1, int arg2, int arg3, int arg4) {
    char path[256];
    char *ext;
    char *vt;
    char *stream;
    char *tmp;
    char *made;

    if (arg4 != 0) {
        vt = PORT_F(GP(char), arg0, 0x60);
        tmp = PORT_FNAT(char *, (char *), vt, 0x12C)((char *) arg0 + PORT_F(S16, vt, 0x128));
        vt = PORT_F(GP(char), arg0, 0x60);
        ext = PORT_FNAT(char *, (char *), vt, 0x114)((char *) arg0 + PORT_F(S16, vt, 0x110));
        fn_801C04B8(path, tmp, arg1, ext);
        made = fn_80263604(fn_801BB8D8(0x1DC), arg1, path, arg3);
        PORT_F(GP(char), arg0, 0x384) = made;
        stream = made;
        PORT_F(GP(char), stream, 0x2C) = arg0;
    } else {
        vt = PORT_F(GP(char), arg0, 0x60);
        tmp = PORT_FNAT(char *, (char *), vt, 0x12C)((char *) arg0 + PORT_F(S16, vt, 0x128));
        vt = PORT_F(GP(char), arg0, 0x60);
        ext = PORT_FNAT(char *, (char *), vt, 0x11C)((char *) arg0 + PORT_F(S16, vt, 0x118));
        fn_801C04B8(path, tmp, arg1, ext);
        stream = fn_802630E8(fn_801BB8D8(0x58), path, arg3);
    }
    tmp = PORT_F(GP(char), stream, 0x20);
    if (tmp == 0) {
        if (stream != 0) {
            vt = PORT_F(GP(char), stream, 0x28);
            PORT_FNAT(void, (char *, int), vt, 0xC)(stream + PORT_F(S16, vt, 8), 3);
        }
        if (arg4 != 0) {
            PORT_F(GP(char), arg0, 0x384) = tmp;
        }
        return 0;
    }
    return stream;
}
}
