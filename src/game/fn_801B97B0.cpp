// Map a DVD status to an error code; unmapped statuses return the supplied default.
extern "C" int DVD__MapStatusToFileError(int st, int d) {
    switch (st) {
    case -1: d = 0x11; break;
    case 0: case 1: case 2: case 7: case 9: case 10: d = 0; break;
    case 4: d = 0xe; break;
    case 5: d = 0xd; break;
    case 6: d = 0xf; break;
    case 11: d = 0x10; break;
    }
    return d;
}
