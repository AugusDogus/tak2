#include "port/types.h"
struct O { char pad[0x34]; S32 f34, f38, f3c; volatile S32 f40, f44;  // written by the DVD callback DvdStream__CommandCallback, polled here
    S32 f48, f4c, f50; };
extern "C" {
extern char lbl_80404C9C[];
extern char lbl_80404C60[];
int DVDGetDriveStatus(void);
int DVD__MapStatusToFileError(int, int);
int DVDGetStreamErrorStatusAsync(char*, void (*)(void));
int DVDPrepareStreamAsync(char*, int, int, void (*)(void));
void DvdStream__CommandCallback(void);
void DvdStream__PrepareCallback(void);
}
extern "C" int fn_80262F28(O* o)
{
    int r = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0x11);
    if (r)
        o->f38 = 0;
    if (o->f48) {
        o->f38 = 0;
        r = 0x11;
    }
    if (o->f44) {
        int a = o->f4c;
        if (a == -1) {
            o->f38 = 0;
            r = 0x11;
        } else if (o->f38 != 0 && a <= 1 && a >= 0)
            o->f3c = a == 1;
    }
    o->f44 = 0;
    o->f50 = r;
    if (o->f3c && o->f38 && !o->f40 && !r) {
        o->f40 = 1;
        o->f44 = 0;
        DVDGetStreamErrorStatusAsync(lbl_80404C9C, DvdStream__CommandCallback);
    }
    if (!o->f38 && !o->f34 && !o->f40 && !o->f50) {
        o->f48 = 0;
        o->f34 = 1;
        DVDPrepareStreamAsync(lbl_80404C60, 0, 0, DvdStream__PrepareCallback);
    }
    return o->f3c;
}
