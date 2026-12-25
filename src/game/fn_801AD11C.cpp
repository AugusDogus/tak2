#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int CARDFreeBlocks(int, S32*, S32*);             // probe the card slot (memory size, sector size)
int MemoryCard__TranslateCardResult(char*, int);                  // map a card error to a status
int CARDOpen(int, char*, char*);           // mount
void CARDClose(char*);
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
// bytes needed for n (vtable at +0xc, entry 0x30)
static inline U32 Need(char* o, int n) { return VFN(U32, (char*, int), o, 0xc, 0x30)(VTHIS(o, 0xc, 0x30), n); }

struct Card { char pad[0x6c]; S32 stat[2]; };
#define STAT(o) (((Card*)(o))->stat)

// Check card `chan`: *need = space for `n`; probe and mount the card and record the status per channel (+0x6c):
// the probe error's status, 0 (mount failed or ok), 4 (too small) or 5 (no free entry).
extern "C" int MemoryCard__CheckSpaceInSlot(char* o, int chan, int n, U32* need) {
    *need = Need(o, n);
    PORT_TEMP0(S32, size);
    PORT_TEMP0(S32, free);
    int r = CARDFreeBlocks(chan, &size, &free);
    if (r) {
        int s = MemoryCard__TranslateCardResult(o, r);
        STAT(o)[chan] = s;
        return s;
    }
    U32 have = Need(o, size);
    r = CARDOpen(chan, F(GP(char), o, 0x64), o + 0x74);
    if (!r) {
        CARDClose(o + 0x74);
        STAT(o)[chan] = r;
        return 0;
    }
    if (have < *need) {
        STAT(o)[chan] = 4;
        return 4;
    }
    if (!free) {
        STAT(o)[chan] = 5;
        return 5;
    }
    STAT(o)[chan] = 0;
    return 0;
}
