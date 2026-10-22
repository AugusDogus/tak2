// main.cpp - replay harness for the guest-memory proof. For each trial in the trial file it
//   1. resets guest memory to the DOL image and applies the trial's setup patches,
//   2. calls the host-compiled decompiled function (gm_invoke) with the trial's arguments,
//   3. answers every callee (gm_call) from the recorded PowerPC run, checking target and arguments,
//   4. compares return value and the final guest-memory diff with what the original PowerPC code did.
#include "gm.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <math.h>

GmRet gm_invoke(const u32* ii, const double* ff);

static const u32 GM_BASE = 0x80000000u, GM_SIZE = 0x01800000u;
static const u32 STACK_LO = 0x80FE0000u, STACK_HI = 0x81000000u;   // PPC-side stack: excluded from the diff
u8* gm_mem; static u8* gm; static std::vector<u8> base;

struct Ev { u32 target; std::vector<u32> ints; std::vector<double> fl; u32 r3; double f1; };
struct Trial {
    std::vector<u32> ai; std::vector<double> af;
    std::vector<std::pair<u32, std::vector<u8>>> patches;
    std::vector<Ev> evs;
    bool hasExpect = false; u32 er3 = 0; double ef1 = 0; bool checkRet = true; bool floatRet = false;
    std::map<u32, u8> memdiff;
};
static Trial* cur; static size_t evi; static std::string problems;
static void prob(const char* fmt, ...) {
    char b[512]; va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
    if (problems.size() < 600) { problems += b; problems += "; "; }
}

extern "C" GmRet gm_call(u32 target, const u32* ints, int ni, const double* fl, int nf) {
    if (evi >= cur->evs.size()) { prob("unexpected extra call %08X", target); return GmRet{0, 0}; }
    Ev& e = cur->evs[evi++];
    if (e.target != target) { prob("call #%zu target %08X expected %08X", evi - 1, target, e.target); return GmRet{e.r3, e.f1}; }
    for (int i = 0; i < ni; i++) if (i >= (int)e.ints.size() || e.ints[i] != ints[i]) { prob("call %08X int arg %d = %08X expected %08X", target, i, ints[i], i < (int)e.ints.size() ? e.ints[i] : 0); break; }
    for (int i = 0; i < nf; i++) {
        double x = fl[i], y = i < (int)e.fl.size() ? e.fl[i] : 0;
        if (!(fabs(x - y) <= 1e-6 * fmax(1.0, fabs(y)))) { prob("call %08X float arg %d = %g expected %g", target, i, x, y); break; }
    }
    return GmRet{e.r3, e.f1};
}

static u64 hex64(const std::string& s) { return strtoull(s.c_str(), 0, 16); }
static double d_of(u64 b) { double d; memcpy(&d, &b, 8); return d; }
static std::vector<u8> unhex(const std::string& s) { std::vector<u8> v; for (size_t i = 0; i + 1 < s.size(); i += 2) v.push_back((u8)strtoul(s.substr(i, 2).c_str(), 0, 16)); return v; }

static void load_dol(const char* path) {
    FILE* f = fopen(path, "rb"); if (!f) { perror("dol"); exit(2); }
    std::vector<u8> d(4 << 20); size_t n = fread(d.data(), 1, d.size(), f); fclose(f); d.resize(n);
    auto be = [&](size_t o) { return bs32(*(u32*)&d[o]); };
    for (int i = 0; i < 18; i++) {
        u32 off = be(i * 4), addr = be(0x48 + i * 4), sz = be(0x90 + i * 4);
        if (sz) memcpy(gm + (addr - GM_BASE), &d[off], sz);
    }
}

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s main.dol trials.txt\n", argv[0]); return 2; }
    void* m = mmap(nullptr, GM_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (m == MAP_FAILED) { perror("mmap guest memory"); return 2; }
    gm = (u8*)m; gm_mem = gm;
    load_dol(argv[1]);
    base.assign(gm, gm + GM_SIZE);
    std::ifstream in(argv[2]);
    std::vector<Trial> trials; std::string line; Trial t; bool open = false;
    while (std::getline(in, line)) {
        std::istringstream ss(line); std::string k; ss >> k;
        if (k == "TRIAL") { t = Trial(); open = true; }
        else if (k == "ARGI") { std::string h; while (ss >> h) t.ai.push_back((u32)hex64(h)); }
        else if (k == "ARGF") { std::string h; while (ss >> h) t.af.push_back(d_of(hex64(h))); }
        else if (k == "PATCH") { std::string a, h; ss >> a >> h; t.patches.push_back({(u32)hex64(a), unhex(h)}); }
        else if (k == "EV") {
            Ev e; std::string h; int ni, nf; ss >> h; e.target = (u32)hex64(h); ss >> ni;
            for (int i = 0; i < ni; i++) { ss >> h; e.ints.push_back((u32)hex64(h)); }
            ss >> nf; for (int i = 0; i < nf; i++) { ss >> h; e.fl.push_back(d_of(hex64(h))); }
            ss >> h; e.r3 = (u32)hex64(h); ss >> h; e.f1 = d_of(hex64(h)); t.evs.push_back(e);
        }
        else if (k == "EXPECT") { std::string a, b, c; ss >> a >> b >> c; t.hasExpect = true; t.er3 = (u32)hex64(a); t.ef1 = d_of(hex64(b)); t.floatRet = c == "f"; t.checkRet = c != "v"; }
        else if (k == "MEMDIFF") { std::string a, h; ss >> a >> h; u32 ad = (u32)hex64(a); auto v = unhex(h); for (size_t i = 0; i < v.size(); i++) t.memdiff[ad + i] = v[i]; }
        else if (k == "END" && open) { trials.push_back(t); open = false; }
    }
    int fail = 0, n = 0;
    for (auto& tr : trials) {
        n++;
        memcpy(gm, base.data(), GM_SIZE);
        for (auto& p : tr.patches) memcpy(gm + (p.first - GM_BASE), p.second.data(), p.second.size());
        std::vector<u8> pre(gm, gm + GM_SIZE);
        cur = &tr; evi = 0; problems.clear();
        GmRet r = gm_invoke(tr.ai.data(), tr.af.data());
        if (evi != tr.evs.size()) prob("%zu of %zu expected calls made", evi, tr.evs.size());
        if (!tr.checkRet) {}
        else if (tr.floatRet) { if (!(fabs(r.f1 - tr.ef1) <= 1e-6 * fmax(1.0, fabs(tr.ef1)))) prob("return float %g expected %g", r.f1, tr.ef1); }
        else if (r.r3 != tr.er3) prob("return %08X expected %08X", r.r3, tr.er3);
        // memory diff
        std::map<u32, u8> got;
        for (u32 o = 0; o < GM_SIZE; o++) {
            u32 a = GM_BASE + o;
            if (a >= STACK_LO && a < STACK_HI) continue;
            if (gm[o] != pre[o]) got[a] = gm[o];
        }
        int bad = 0;
        for (auto& kv : tr.memdiff) { auto it = got.find(kv.first); if (it == got.end() || it->second != kv.second) { if (bad++ < 3) prob("mem %08X = %02X expected %02X", kv.first, it == got.end() ? pre[kv.first - GM_BASE] : it->second, kv.second); } }
        for (auto& kv : got) if (!tr.memdiff.count(kv.first)) { if (bad++ < 3) prob("mem %08X written %02X (original left it %02X)", kv.first, kv.second, pre[kv.first - GM_BASE]); }
        if (bad > 3) prob("%d memory mismatches", bad);
        if (!problems.empty()) { fail++; if (fail <= 5) printf("  trial %d FAIL: %s\n", n, problems.c_str()); }
    }
    printf("%d trials, %d failed\n", n, fail);
    return fail ? 1 : 0;
}
