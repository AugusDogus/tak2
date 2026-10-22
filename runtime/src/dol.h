// dol.h - GameCube DOL loader
#pragma once
#include "guest_mem.h"
struct Dol {
    u32 entry = 0, bss_addr = 0, bss_size = 0;
    struct Sec { u32 addr, size; bool code; };
    std::vector<Sec> secs;
    // copy the sections into guest memory (bss stays zero: the reservation starts zeroed)
    void load(const std::string& path, GuestMem& mem);
};
