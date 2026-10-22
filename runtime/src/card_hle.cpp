// card_hle.cpp - the game's memory-card calls. The Nintendo SDK CARD code in the DOL talks to the EXI hardware; instead its entry points (the ones the game calls:
// found by call-site analysis, see docs/port/memory_card.md) are replaced by host handlers that work on a card image (card_shell.cpp). All calls the game
// makes are the synchronous SDK variants, so results are returned immediately. Guest structs are big-endian and are marshalled field by field.
#include "card_shell.h"
#include "ppc.h"
#include <cstring>
#include <string>

namespace {
GuestMem* gm = nullptr;
inline s32 rd(u32 a) { return (s32)gm->rd32(a); }
inline void wr(u32 a, s32 v) { gm->wr32(a, (u32)v); }
void put_fi(u32 a, const CardFileInfo& f) { wr(a, f.chan); wr(a + 4, f.fileNo); wr(a + 8, f.offset); wr(a + 12, f.length); gm->wr16(a + 16, f.iBlock); }
CardFileInfo get_fi(u32 a) { CardFileInfo f; f.chan = rd(a); f.fileNo = rd(a + 4); f.offset = rd(a + 8); f.length = rd(a + 12); f.iBlock = (unsigned short)gm->rd16(a + 16); return f; }
void put_stat(u32 a, const CardStat& s) {
    gm->write_bytes(a, s.fileName, 32); wr(a + 0x20, s.length); wr(a + 0x24, s.time); gm->write_bytes(a + 0x28, s.gameName, 4); gm->write_bytes(a + 0x2c, s.company, 2);
    gm->wr8(a + 0x2e, s.bannerFormat); wr(a + 0x30, s.iconAddr); gm->wr16(a + 0x34, s.iconFormat); gm->wr16(a + 0x36, s.iconSpeed); wr(a + 0x38, s.commentAddr);
    wr(a + 0x3c, s.offsetBanner); wr(a + 0x40, s.offsetBannerTlut); for (int i = 0; i < 8; i++) wr(a + 0x44 + 4 * i, s.offsetIcon[i]); wr(a + 0x64, s.offsetIconTlut); wr(a + 0x68, s.offsetData);
}
CardStat get_stat(u32 a) {
    CardStat s{}; gm->read_bytes(a, s.fileName, 32); s.length = rd(a + 0x20); s.time = rd(a + 0x24); gm->read_bytes(a + 0x28, s.gameName, 4); gm->read_bytes(a + 0x2c, s.company, 2);
    s.bannerFormat = (unsigned char)gm->rd8(a + 0x2e); s.iconAddr = rd(a + 0x30); s.iconFormat = (unsigned short)gm->rd16(a + 0x34); s.iconSpeed = (unsigned short)gm->rd16(a + 0x36); s.commentAddr = rd(a + 0x38);
    s.offsetBanner = rd(a + 0x3c); s.offsetBannerTlut = rd(a + 0x40); for (int i = 0; i < 8; i++) s.offsetIcon[i] = rd(a + 0x44 + 4 * i); s.offsetIconTlut = rd(a + 0x64); s.offsetData = rd(a + 0x68);
    return s;
}
HleRet ret(int v) { return HleRet{true, (u32)v}; }
}

void install_card_hle(Cpu& cpu, GuestMem& mem, const std::string& dir) {
    gm = &mem;
    cardshell::init(dir.c_str(), "G2FE", "78");
    auto S = [&](u32 addr, std::function<HleRet(Cpu&)> fn) { cpu.set_hle(addr, std::move(fn)); };
    S(0x8031756C, [](Cpu&) { return HleRet{false, 0}; });                                                    // CARDInit (done above)
    S(0x80317774, [](Cpu& c) { int b = 0, f = 0; int r = cardshell::free_blocks((int)c.r[3], &b, &f); if (c.r[4]) wr(c.r[4], b); if (c.r[5]) wr(c.r[5], f); return ret(r); });   // CARDFreeBlocks
    S(0x803178C4, [](Cpu& c) { unsigned short s = 0; int r = cardshell::mem_size((int)c.r[3], &s); if (c.r[4]) gm->wr16(c.r[4], s); return ret(r); });                              // CARDGetMemSize
    S(0x80318FAC, [](Cpu& c) { return ret(cardshell::check((int)c.r[3])); });                                 // CARDCheck
    S(0x803190CC, [](Cpu& c) { return ret(cardshell::probe((int)c.r[3])); });                                 // CARDProbe
    S(0x80319104, [](Cpu& c) { int m = 0, s = 0; int r = cardshell::probe_ex((int)c.r[3], &m, &s); if (c.r[4]) wr(c.r[4], m); if (c.r[5]) wr(c.r[5], s); return ret(r); });              // CARDProbeEx
    S(0x80319968, [](Cpu& c) { return ret(cardshell::mount((int)c.r[3])); });                                 // CARDMount(chan, workArea, detachCb)
    S(0x80319A4C, [](Cpu& c) { return ret(cardshell::unmount((int)c.r[3])); });                               // CARDUnmount
    S(0x8031A294, [](Cpu& c) { return ret(cardshell::format((int)c.r[3])); });                                // CARDFormat
    S(0x8031A75C, [](Cpu& c) { CardFileInfo f{}; f.chan = -1; std::string nm = gm->cstr(c.r[4], 33); int r = cardshell::open((int)c.r[3], nm.c_str(), &f); if (r >= 0) put_fi(c.r[5], f); else wr(c.r[5], -1); return ret(r); });   // CARDOpen
    S(0x8031A878, [](Cpu& c) { CardFileInfo f = get_fi(c.r[3]); int r = cardshell::close(&f); wr(c.r[3], -1); return ret(r); });                                                  // CARDClose
    S(0x8031AC24, [](Cpu& c) { CardFileInfo f{}; std::string nm = gm->cstr(c.r[4], 33); int r = cardshell::create((int)c.r[3], nm.c_str(), c.r[5], &f); if (r >= 0) put_fi(c.r[6], f); fprintf(stderr, "[card] create chan %d \"%s\" size %u -> %d\n", (int)c.r[3], nm.c_str(), c.r[5], r); return ret(r); });   // CARDCreate
    S(0x8031B098, [](Cpu& c) { CardFileInfo f = get_fi(c.r[3]); int len = (int)c.r[5]; std::string tmp(len > 0 ? len : 0, '\0'); int r = cardshell::read(&f, tmp.data(), len, (int)c.r[6]); if (r >= 0 && len > 0) gm->write_bytes(c.r[4], tmp.data(), len); return ret(r); });   // CARDRead
    S(0x8031B414, [](Cpu& c) { CardFileInfo f = get_fi(c.r[3]); int len = (int)c.r[5]; std::string tmp(len > 0 ? len : 0, '\0'); if (len > 0) gm->read_bytes(c.r[4], tmp.data(), len); int wr_ = cardshell::write(&f, tmp.data(), len, (int)c.r[6]); fprintf(stderr, "[card] write file %d len %d off %d -> %d\n", f.fileNo, len, (int)c.r[6], wr_); return ret(wr_); });   // CARDWrite
    S(0x8031B610, [](Cpu& c) { std::string nm = gm->cstr(c.r[4], 33); return ret(cardshell::remove((int)c.r[3], nm.c_str())); });             // CARDDelete
    S(0x8031B850, [](Cpu& c) { CardStat s{}; int r = cardshell::get_status((int)c.r[3], (int)c.r[4], &s); if (r >= 0) put_stat(c.r[5], s); return ret(r); });            // CARDGetStatus
    S(0x8031BAD8, [](Cpu& c) { CardStat s = get_stat(c.r[5]); return ret(cardshell::set_status((int)c.r[3], (int)c.r[4], &s)); });                                    // CARDSetStatus
}
