#include "boot.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <sstream>

void Game::init(const std::string& dolp, const std::string& envd, const std::string& isop) {
    dolp_ = dolp; dol.load(dolp, mem);
    have_disc = !isop.empty() && disc.open(isop);
    { std::ifstream f(envd + "/funcs.tsv"); std::string l;
      while (std::getline(f, l)) { u32 a, s; if (sscanf(l.c_str(), "%x %x", &a, &s) == 2) { cpu.fstarts.push_back(a); cpu.fsize[a] = s; } }
      std::sort(cpu.fstarts.begin(), cpu.fstarts.end()); }
    std::map<u32, std::string> stubs;
    { std::ifstream f(envd + "/stubs.tsv"); std::string l;
      while (std::getline(f, l)) { std::istringstream ss(l); std::string a, n; ss >> a >> n; if (!a.empty()) stubs[strtoul(a.c_str(), 0, 16)] = n; } }
    std::map<std::string, u32> sym;
    { std::ifstream f(envd + "/syms.tsv"); std::string l;
      while (std::getline(f, l)) { std::istringstream ss(l); std::string n, a; ss >> n >> a; if (!n.empty()) sym[n] = strtoul(a.c_str(), 0, 16); } }
    if (native_gx) {
        // GX 0x8031D000-0x80324848 and GD up to 0x803279A8 run natively; GXSetDrawSync/ReadDrawSync stay HLE (drawsync token) and GXDrawDone
        // (waits for a PE finish interrupt that never comes) stays a stub. Same rule as tools/port/bootenv.py native_gx.
        for (auto it = stubs.begin(); it != stubs.end();)
            if (it->first >= 0x8031D000u && it->first < 0x803279A8u && it->first != 0x80320474u && it->first != 0x80320528u && it->first != 0x80320534u) it = stubs.erase(it);
            else ++it;
        // the projection builders (MTXPerspective/MTXOrtho) and the helper at 0x8030DFF8 were stubbed as "video helpers": with them as no-ops no 3D
        // projection is ever built and the game submits no 3D geometry at all
        for (u32 a : {0x8030DFF8u, 0x8030E18Cu, 0x8030E25Cu, 0x8030E0C0u}) stubs.erase(a);
        gx.attach(mem);
    }
    if (native_ax) {
        // run the SDK's AX voice allocator natively (AXInit .. __AXVPBInit, AXAcquireVoice, ...); the DSP library (0x80315BD4+) stays HLE
        for (auto it = stubs.begin(); it != stubs.end();)
            if (it->first >= 0x8030FDD4u && it->first < 0x80315BD4u) it = stubs.erase(it); else ++it;
    }
    if (have_disc) os.set_disc(&disc);
    os.install(stubs);
    for (const char* nm : {"memset", "memcpy", "memmove"}) {
        if (!sym.count(nm)) continue;
        bool isset = std::string(nm) == "memset";
        cpu.set_hle(sym[nm], [isset, this](Cpu& e) -> HleRet {
            u32 d = e.r[3], n = e.r[5];
            if (const u32 to = GuestMem::canon(d), room = GuestMem::kBase + GuestMem::kSpan - to; to && n <= room && !mem.write_hook) {   // straight in the memory
                if (isset) { memset(mem.host(to), (u8)e.r[4], n); return HleRet{true, d}; }
                if (const u32 from = GuestMem::canon(e.r[4]); from && n <= GuestMem::kBase + GuestMem::kSpan - from) { memmove(mem.host(to), mem.host(from), n); return HleRet{true, d}; }
            }
            if (isset) { std::vector<u8> b(n, (u8)e.r[4]); if (n) mem.write_bytes(d, b.data(), n); }
            else { std::vector<u8> b(n); if (n) { mem.read_bytes(e.r[4], b.data(), n); mem.write_bytes(d, b.data(), n); } }
            return HleRet{true, d};
        });
    }
    cpu.set_hle(0x80000008u, [this](Cpu&) -> HleRet { os.thread_exit(); return HleRet{false, 0}; });
    cpu.set_hle(0x80196E34u, [](Cpu&) { return HleRet{true, 0}; });
    cpu.record_calls = false;
    power_on();
}

void Game::power_on() {
    for (auto kv : std::vector<std::pair<u32, u32>>{{0x80000028, 0x01800000}, {0x8000002C, 0x10000002}, {0x800000D0, 0x01800000}, {0x800000EC, 0x81800000},
                                                     {0x800000F0, 0x01800000}, {0x800000F8, 162000000}, {0x800000FC, 486000000}, {0x80000034, 0x81700000},
                                                     {0x80000038, 0}, {0x800000CC, 1}})
        mem.wr32(kv.first, kv.second);
    cpu.r[1] = 0x804174E0; cpu.pc = dol.entry;
}

void Game::reset() {
    os.shutdown(); os.reset(); gx.reset();
    const std::vector<u8> zero(GuestMem::kSpan, 0); mem.write_bytes(GuestMem::kBase, zero.data(), zero.size()); memset(mem.locked_cache(), 0, 0x4000);
    dol.load(dolp_, mem);
    cpu.load(Ctx{}); cpu.msr = 0x2000; cpu.spr.clear(); cpu.switch_pending = cpu.aot_div = false; cpu.hle_skip = 0;
    power_on();
}

std::string Game::run(u64 steps) {
    std::string status = "steps";
    os.set_run_limit(steps); cpu.link_aot();
    try { if (os.restored()) { bool st = false; os.run_restored(steps, st); } else cpu.run(steps); } catch (Halt& h) {
        status = std::string("HALT: ") + h.what();
        // diagnostic: pc, lr and the saved-LR chain of the stack (PowerPC EABI: back chain at sp, saved LR at sp+4)
        fprintf(stderr, "halt at pc %08X lr %08X r1 %08X; frames:", cpu.pc, cpu.lr, cpu.r[1]);
        u32 sp = cpu.r[1];
        for (int k = 0; k < 14 && mem.is_ram(sp) && sp; k++) { u32 back = mem.rd32(sp); fprintf(stderr, " %08X", mem.is_ram(back) ? mem.rd32(back + 4) : 0); if (!mem.is_ram(back) || back <= sp) break; sp = back; }
        fprintf(stderr, "\n");
        if (const char* d = getenv("TAK2_DUMP")) {   // TAK2_DUMP=ADDR[,ADDR...] : 0x80 bytes of guest memory at each, after a halt
            for (const char* q = d; *q;) { u32 a = strtoul(q, 0, 16); fprintf(stderr, "mem @%08X:", a); for (int k = 0; k < 32; k++) { if (k % 8 == 0) fprintf(stderr, "\n  %08X:", a + 4 * k); fprintf(stderr, " %08X", mem.rd32(a + 4 * k)); } fprintf(stderr, "\n"); while (*q && *q != ',') q++; if (*q) q++; }
        }
        if (getenv("TAK2_HALT_DUMP")) {
            for (int r = 0; r < 32; r++) fprintf(stderr, "r%d=%08X%s", r, cpu.r[r], r % 8 == 7 ? "\n" : " ");
            u32 a = cpu.r[1]; fprintf(stderr, "stack @%08X:", a);
            for (int k = 0; k < 48; k++) { if (k % 8 == 0) fprintf(stderr, "\n  "); fprintf(stderr, " %08X", mem.rd32(a + 4 * k)); }
            fprintf(stderr, "\n");
        }
    }
    if (cpu.stop_flag && status == "steps") status = "stopped";
    os.shutdown();
    return status;
}
