// card_shell.cpp - see card_shell.h. Includes the Aurora CARD API; nothing else of the runtime.
#include "card_shell.h"
#include <dolphin/card.h>
#include <cstring>
#include <filesystem>

#include <cstring>
namespace aurora { extern char g_gameName[4]; }
namespace cardshell {
static void to_aurora(const CardFileInfo& a, CARDFileInfo& b) { b.chan = a.chan; b.fileNo = a.fileNo; b.offset = a.offset; b.length = a.length; b.iBlock = a.iBlock; }
static void from_aurora(const CARDFileInfo& a, CardFileInfo& b) { b.chan = a.chan; b.fileNo = a.fileNo; b.offset = a.offset; b.length = a.length; b.iBlock = a.iBlock; }
static_assert(sizeof(CardStat) == sizeof(CARDStat), "CardStat mirrors CARDStat");

void init(const char* dir, const char* game, const char* maker) {
    std::error_code ec; std::filesystem::create_directories(dir, ec);
    std::memcpy(aurora::g_gameName, game, 4);   // CARDSetBasePath derives the image name (MemoryCardA.<region>.raw) from the game name; CARDInit sets it too late, and an empty name made Aurora fall back to its own user folder (--card-dir was ignored)
    CARDSetLoadType(CARD_RAWIMAGE);          // one memory card image per slot, formatted on first use (a .gci folder would also work)
    CARDSetBasePath(dir, -1);
    CARDInit(game, maker);
}
int probe(int chan) { s32 m = 0, s = 0; return CARDProbeEx(chan, &m, &s) == CARD_RESULT_READY ? 1 : 0; }
int probe_ex(int chan, int* m, int* s) { s32 a = 0, b = 0; int r = CARDProbeEx(chan, &a, &b); if (m) *m = a; if (s) *s = b; return r; }
int mount(int chan) { return CARDMount(chan, nullptr, nullptr); }
int unmount(int chan) { return CARDUnmount(chan); }
int check(int chan) { return CARDCheck(chan); }
int format(int chan) { return CARDFormat(chan); }
int free_blocks(int chan, int* b, int* f) { s32 x = 0, y = 0; int r = CARDFreeBlocks(chan, &x, &y); if (b) *b = x; if (f) *f = y; return r; }
int mem_size(int chan, unsigned short* s) { u16 v = 0; int r = CARDGetMemSize(chan, &v); if (s) *s = v; return r; }
int open(int chan, const char* name, CardFileInfo* fi) { CARDFileInfo t{}; int r = CARDOpen(chan, name, &t); from_aurora(t, *fi); return r; }
int close(CardFileInfo* fi) { CARDFileInfo t; to_aurora(*fi, t); return CARDClose(&t); }
int create(int chan, const char* name, unsigned size, CardFileInfo* fi) { CARDFileInfo t{}; int r = CARDCreate(chan, name, size, &t); from_aurora(t, *fi); return r; }
int remove(int chan, const char* name) { return CARDDelete(chan, name); }
int read(const CardFileInfo* fi, void* buf, int len, int off) { CARDFileInfo t; to_aurora(*fi, t); return CARDRead(&t, buf, len, off); }
int write(const CardFileInfo* fi, const void* buf, int len, int off) { CARDFileInfo t; to_aurora(*fi, t); return CARDWrite(&t, buf, len, off); }
int get_status(int chan, int file_no, CardStat* st) { CARDStat t{}; int r = CARDGetStatus(chan, file_no, &t); memcpy(st, &t, sizeof t); return r; }
int set_status(int chan, int file_no, const CardStat* st) { CARDStat t; memcpy(&t, st, sizeof t); return CARDSetStatus(chan, file_no, &t); }
}
