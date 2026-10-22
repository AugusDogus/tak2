// card_shell.h - memory card back end (Aurora's Dolphin-API CARD module on top of kabufuda: .gci folder or raw image). Plain types only: the Aurora
// headers clash with the guest-memory typedefs, so the SDK structs are mirrored here in host byte order and marshalled by card_hle.cpp.
#pragma once
struct CardFileInfo { int chan, fileNo, offset, length; unsigned short iBlock; };
struct CardStat {
    char fileName[32]; unsigned length, time; unsigned char gameName[4], company[2], bannerFormat;
    unsigned iconAddr; unsigned short iconFormat, iconSpeed; unsigned commentAddr, offsetBanner, offsetBannerTlut, offsetIcon[8], offsetIconTlut, offsetData;
};
namespace cardshell {
void init(const char* dir, const char* game, const char* maker);
int probe(int chan);                                   // 1 when a card is inserted
int probe_ex(int chan, int* mem_size, int* sector_size);
int mount(int chan); int unmount(int chan); int check(int chan); int format(int chan);
int free_blocks(int chan, int* bytes, int* files);
int mem_size(int chan, unsigned short* size);
int open(int chan, const char* name, CardFileInfo* fi); int close(CardFileInfo* fi);
int create(int chan, const char* name, unsigned size, CardFileInfo* fi); int remove(int chan, const char* name);
int read(const CardFileInfo* fi, void* buf, int len, int off); int write(const CardFileInfo* fi, const void* buf, int len, int off);
int get_status(int chan, int file_no, CardStat* st); int set_status(int chan, int file_no, const CardStat* st);
}
