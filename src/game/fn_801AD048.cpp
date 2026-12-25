#include "port/types.h"
struct Card { S32 on; char pad4[0x50]; GP(char) work[6]; S32 stat[2]; };
extern "C" {
int CARDProbeEx(int, S32*, S32*);             // CARDProbeEx
int MemoryCard__TranslateCardResult(Card*, int);                  // map a card error to a status
int CARDMount(int, char*, int);
int CARDCheck(int);
}
extern "C" int fn_801AD048(Card* o, int chan)
{
    if (!o->on) return 12;
    PORT_TEMP0(S32, size);
    PORT_TEMP0(S32, sector);
    int r;
    do {
        r = CARDProbeEx(chan, &size, &sector);
    } while (r == -1);
    int s = MemoryCard__TranslateCardResult(o, r);
    if (s) {
        o->stat[chan] = s;
        return s;
    }
    if (sector != 0x2000) {
        o->stat[chan] = 8;
        return 8;
    }
    r = CARDMount(chan, o->work[chan], 0);
    if (r == 0 || r == -6) {
        r = CARDCheck(chan);
        s = MemoryCard__TranslateCardResult(o, r);
        o->stat[chan] = s;
        return s;
    }
    s = MemoryCard__TranslateCardResult(o, r);
    o->stat[chan] = s;
    return s;
}
