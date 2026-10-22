// main_trace - run main.dol from its entry point on the C++ interpreter with the HLE OS layer and write the call trace
// in the same format as tools/port/boot_trace.py --all (minus names/depth), for diffing against the Python reference.
// usage: trace --dol main.dol --env build/port/env [--iso disc.iso] [--steps N] [--calls out.tsv]
#include "disc.h"
#include "dol.h"
#include "os_hle.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <set>
#ifdef TAK2_HOST_OVERRIDES
void install_host_overrides(Cpu&);
void gm_bind(Cpu&, GuestMem&);
#endif

int main(int argc, char** argv) {
    std::string dolp, envd, isop, callsp, dumpp; u64 steps = 5000000; bool overrides = false; bool selftest = false; int stopvb = 0; u32 watchaddr = 0; u32 peekaddr = 0, peekoff = 0; std::string only; u32 stopaddr = 0; int stopn = 0;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--dol") dolp = argv[++i]; else if (a == "--env") envd = argv[++i]; else if (a == "--iso") isop = argv[++i];
        else if (a == "--overrides") overrides = true; else if (a == "--only") only = argv[++i]; else if (a == "--selftest") selftest = true; else if (a == "--stop-vblank") stopvb = atoi(argv[++i]); else if (a == "--watch") watchaddr = strtoul(argv[++i], 0, 16); else if (a == "--peek") { peekaddr = strtoul(argv[++i], 0, 16); peekoff = strtoul(argv[++i], 0, 16); } else if (a == "--stop-at") { stopaddr = strtoul(argv[++i], 0, 16); stopn = atoi(argv[++i]); } else if (a == "--dump") dumpp = argv[++i];
        else if (a == "--steps") steps = strtoull(argv[++i], 0, 10); else if (a == "--calls") callsp = argv[++i];
    }
    if (dolp.empty() || envd.empty()) { fprintf(stderr, "usage: trace --dol main.dol --env DIR [--iso X] [--steps N] [--calls out.tsv]\n"); return 2; }
    try {
        GuestMem mem; Cpu cpu(mem); Dol dol; dol.load(dolp, mem);
        Disc disc; bool have_disc = !isop.empty() && disc.open(isop);
        { std::ifstream f(envd + "/funcs.tsv"); std::string l;
          while (std::getline(f, l)) { u32 a, s; if (sscanf(l.c_str(), "%x %x", &a, &s) == 2) { cpu.fstarts.push_back(a); cpu.fsize[a] = s; } }
          std::sort(cpu.fstarts.begin(), cpu.fstarts.end()); }
        std::map<u32, std::string> stubs;
        { std::ifstream f(envd + "/stubs.tsv"); std::string l;
          while (std::getline(f, l)) { std::istringstream ss(l); std::string a, n; ss >> a >> n; if (!a.empty()) stubs[strtoul(a.c_str(), 0, 16)] = n; } }
        std::map<std::string, u32> sym;
        { std::ifstream f(envd + "/syms.tsv"); std::string l;
          while (std::getline(f, l)) { std::istringstream ss(l); std::string n, a; ss >> n >> a; if (!n.empty()) sym[n] = strtoul(a.c_str(), 0, 16); } }
        OsHle os(cpu, mem);
        struct Guard { OsHle& o; ~Guard() { o.shutdown(); } } guard{os};
        if (have_disc) os.set_disc(&disc);
        os.install(stubs);
        // libc natives and runtime hooks (same as tools/port/bootenv.py)
        for (const char* nm : {"memset", "memcpy", "memmove"}) {
            if (!sym.count(nm)) continue;
            bool isset = std::string(nm) == "memset";
            cpu.set_hle(sym[nm], [isset, &mem](Cpu& e) -> HleRet {
                u32 d = e.r[3], n = e.r[5];
                if (isset) { std::vector<u8> b(n, (u8)e.r[4]); if (n) mem.write_bytes(d, b.data(), n); }
                else { std::vector<u8> b(n); if (n) { mem.read_bytes(e.r[4], b.data(), n); mem.write_bytes(d, b.data(), n); } }
                return HleRet{true, d};
            });
        }
        cpu.set_hle(0x80000008u, [&os](Cpu&) -> HleRet { os.thread_exit(); return HleRet{false, 0}; });
        cpu.set_hle(0x80196E34u, [](Cpu&) { return HleRet{true, 0}; });
        for (auto kv : std::vector<std::pair<u32, u32>>{{0x80000028, 0x01800000}, {0x8000002C, 0x10000002}, {0x800000D0, 0x01800000}, {0x800000EC, 0x81800000},
                                                         {0x800000F0, 0x01800000}, {0x800000F8, 162000000}, {0x800000FC, 486000000}, {0x80000034, 0x81700000},
                                                         {0x80000038, 0}, {0x800000CC, 1}})
            mem.wr32(kv.first, kv.second);
#ifdef TAK2_HOST_OVERRIDES
        if (overrides) {
            gm_bind(cpu, mem);
            std::map<u32, HleFn> before = {cpu.hle.begin(), cpu.hle.end()};
            install_host_overrides(cpu);
            if (!only.empty()) {   // keep only the listed override addresses (hex, comma separated); restore everything else
                std::set<u32> keep; std::stringstream ss(only); std::string tok;
                while (std::getline(ss, tok, ',')) keep.insert(strtoul(tok.c_str(), 0, 16));
                for (auto it = cpu.hle.begin(); it != cpu.hle.end();) {
                    if (!before.count(it->first) && !keep.count(it->first)) it = cpu.hle.erase(it);
                    else if (before.count(it->first) && !keep.count(it->first) && false) ++it;
                    else ++it;
                }
            }
        }
#endif
        if (stopvb) { int seen = 0; os.on_call = [&](u64, u32, const std::string& n) { if (n == "VIWaitForRetrace" && ++seen == stopvb) cpu.stop_flag = true; }; }
        if (stopaddr) {
            cpu.record_calls = false; int seen = 0;
            cpu.call_hook = [&](u32 t, u32, int) { if (t == stopaddr && ++seen == stopn) cpu.stop_flag = true; };
        }
        if (peekaddr) {
            cpu.record_calls = false;
            auto prev = cpu.call_hook;
            cpu.call_hook = [&, prev](u32 t, u32 c, int k) { if (prev) prev(t, c, k); if (t == peekaddr) fprintf(stderr, "peek step %llu r3=%08X [r3+%X]=%08X\n", (unsigned long long)cpu.steps, cpu.r[3], peekoff, mem.rd32(cpu.r[3] + peekoff)); };
        }
        cpu.r[1] = 0x804174E0; cpu.pc = dol.entry;
        auto t0 = std::chrono::steady_clock::now();
        std::string status = "steps";
        os.set_run_limit(steps);
        try { cpu.run(steps); } catch (Halt& h) { status = std::string("HALT: ") + h.what(); }
        if (os.has_stopped_ctx && cpu.stop_flag) { cpu.load(os.stopped_ctx); cpu.pc = os.stopped_pc; }
        double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        fprintf(stderr, "result: %s steps %llu pc %08X lr %08X frames %d  (%.2fs, %.1f MIPS)\n", status.c_str(), (unsigned long long)cpu.steps, cpu.pc, cpu.lr, os.frames(), secs, cpu.steps / secs / 1e6);
        if (selftest && cpu.stop_flag) {
            // differential test of an override on live game state: run the function at its entry once interpreted and once through
            // the override from identical snapshots, compare return value and the whole of MEM1
            u32 entry = cpu.pc;
            auto hit = cpu.hle.find(entry);
            if (hit == cpu.hle.end()) { fprintf(stderr, "selftest: no override at %08X\n", entry); return 3; }
            HleFn ovr = hit->second;
            std::vector<u8> s0(GuestMem::kMem1Size); memcpy(s0.data(), mem.host(0x80000000u), s0.size());
            auto os0 = os.save(); Ctx c0 = cpu.save(); u32 lr0 = cpu.lr, pc0 = cpu.pc; u64 st0 = cpu.steps;
            auto run_once = [&](bool use_override, std::vector<u8>& out, u32& r3, double& f1) {
                memcpy(mem.host(0x80000000u), s0.data(), s0.size()); cpu.load(c0); os.restore(os0); cpu.stop_flag = false; cpu.call_hook = nullptr;
                if (!use_override) cpu.hle.erase(entry); else cpu.hle[entry] = ovr;
                cpu.lr = 0x80000004u; cpu.pc = entry;
                cpu.run(cpu.steps + 5000000, 0x80000004u);
                r3 = cpu.r[3]; f1 = cpu.f[1];
                out.assign(mem.host(0x80000000u), mem.host(0x80000000u) + GuestMem::kMem1Size);
            };
            std::vector<u8> A, B; u32 ra, rb; double fa, fb;
            const char* modename = "interp";
            if (watchaddr) mem.write_hook = [&](u32 a, int sz, u32 v) { if (a <= watchaddr + 3 && a + sz > watchaddr) printf("  [%s] write %08X size %d value %08X at pc %08X (fn %08X) lr %08X\n", modename, a, sz, v, cpu.pc, cpu.func_of(cpu.pc), cpu.lr); };
            run_once(false, A, ra, fa); modename = "override"; run_once(true, B, rb, fb); mem.write_hook = nullptr;
            size_t nd = 0; std::vector<std::pair<u32, u32>> rg;
            u32 slo = c0.r[1] - 0x4000, shi = c0.r[1] + 8;   // dead stack below the caller's frame: the interpreted callee writes there, the host one does not
            for (size_t k = 0; k < A.size(); k++) if (A[k] != B[k]) {
                u32 ad = 0x80000000u + (u32)k;
                if (ad >= slo && ad < shi) continue;
                nd++;
                if (!rg.empty() && ad - rg.back().second <= 8) rg.back().second = ad; else rg.push_back({ad, ad});
            }
            printf("selftest %08X: r3 interp=%08X override=%08X, f1 %g/%g, %zu bytes differ in %zu ranges\n", entry, ra, rb, fa, fb, nd, rg.size());
            for (size_t k = 0; k < rg.size() && k < 40; k++) {
                printf("  %08X-%08X", rg[k].first, rg[k].second);
                if (true) {
                    printf("  interp:"); for (u32 a = rg[k].first; a <= rg[k].second && a < rg[k].first + 8; a++) printf(" %02X", A[a - 0x80000000u]);
                    printf("  override:"); for (u32 a = rg[k].first; a <= rg[k].second && a < rg[k].first + 8; a++) printf(" %02X", B[a - 0x80000000u]);
                    printf("  before:"); for (u32 a = rg[k].first; a <= rg[k].second && a < rg[k].first + 8; a++) printf(" %02X", s0[a - 0x80000000u]);
                }
                printf("\n");
            }
            (void)lr0; (void)pc0; (void)st0;
            return nd == 0 ? 0 : 4;
        }
        if (!dumpp.empty()) { FILE* f = fopen(dumpp.c_str(), "wb"); fwrite(mem.host(0x80000000u), 1, GuestMem::kMem1Size, f); fclose(f); }
        if (!callsp.empty()) {
            FILE* f = fopen(callsp.c_str(), "w");
            static const char* kn[] = {"bl", "blrl", "bctrl", "tail", "tail-ind"};
            for (auto& c : cpu.calls) fprintf(f, "%llu\t%08X\t%08X\t%s\n", (unsigned long long)c.step, c.target, c.caller, kn[c.kind]);
            fclose(f);
        }
    } catch (std::exception& e) { fprintf(stderr, "fatal: %s\n", e.what()); return 1; }
    return 0;
}
