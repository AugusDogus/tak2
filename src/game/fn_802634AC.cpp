#include "port/types.h"
#include "game/vtab.h"
extern "C" int DVDGetDriveStatus(void);
extern "C" int DVD__MapStatusToFileError(int, int);
struct O;
extern "C" void fn_8026347C(O*);
struct OB {
    char pad[0x28];
    VS1(a0)
    virtual void Go();
};
struct O : OB {
    char pad2[0xa4 - 0x2c];
    S32 a4;
    char pad3[0x134 - 0xa8];
    S32 f134;
    char pad4[0x1cc - 0x138];
    S32 f1cc, f1d0, f1d4, f1d8;
};
extern "C" int AxStream__Update(O* o) {
    int s = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0x11);
    if (s) {
        if (!o->f1d4 && o->f1d0) {
            fn_8026347C(o);
            if (o->a4) o->f1d8 = o->f1d8 + 1;
            if (o->f134) o->f1d8 = o->f1d8 + 1;
        }
    } else {
        if (o->f1d4 && !o->f1d8 && o->f1d0) o->Go();
    }
    int r = 0;
    o->f1d4 = s;
    if (o->f1cc || o->f1d0) r = 1;
    return r;
}
