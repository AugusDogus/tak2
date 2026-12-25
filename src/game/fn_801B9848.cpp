#include "port/types.h"
extern "C" { extern S32 gFileError; int DVDGetDriveStatus(); int DVDGetTransferredSize(void*); int DVD__MapStatusToFileError(int, int); }
extern "C" int DvdFile__PollStatus(S32* s, S32* out) {
    int d;
    switch (s[6]) {
    case 1: d = 2; break;
    case 3: d = 9; break;
    case 2: d = 3; break;
    }
    if (s[5] == 0) {
        s[1] = s[1] + s[4];
        return 1;
    }
    int st = DVDGetDriveStatus();
    if ((unsigned)(st - 1) <= 1 && out) *out = DVDGetTransferredSize(&s[10]);
    int r = DVD__MapStatusToFileError(st, d);
    gFileError = r;
    s[7] = r;
    return 0;
}
