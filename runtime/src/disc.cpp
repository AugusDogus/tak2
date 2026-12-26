#include "disc.h"
#include <algorithm>
#include <cstdio>

Disc::~Disc() { if (f_) fclose(f_); }

static u32 be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

std::string Disc::problem(const std::string& path, const std::string& dol) {
    struct File { FILE* f; explicit File(const std::string& p) : f(fopen(p.c_str(), "rb")) {} ~File() { if (f) fclose(f); } };
    File img(path); if (!img.f) return "The disc image " + path + " is not there or cannot be read.";
    u8 h[0x440]; if (fread(h, 1, sizeof h, img.f) != sizeof h || be32(h + 0x1C) != 0xC2339F3Du) return path + " is not a GameCube disc image (.rvz, .ciso and .gcz files have to be converted to .iso first, for example with Dolphin).";
    if (std::string((const char*)h, 6) != "G2FE78") return path + " is another disc (" + std::string((const char*)h, 6) + "). The game needs Tak 2: The Staff of Dreams, USA (G2FE78).";
    File d(dol); if (!d.f) return "The file " + dol + " is missing. Build the app again.";
    std::vector<u8> a(1 << 16), b(1 << 16); fseeko(img.f, be32(h + 0x420), SEEK_SET);
    for (size_t n; (n = fread(a.data(), 1, a.size(), d.f)) > 0;)
        if (fread(b.data(), 1, n, img.f) != n || !std::equal(a.begin(), a.begin() + (long)n, b.begin())) return path + " is damaged, or a revision of the game that this app was not built from.";
    // the end of the last file in the disc's table: a copy that was cut short has the game's program (it lies at the front) but not its levels
    const u32 fst = be32(h + 0x424), fsz = be32(h + 0x428); std::vector<u8> t(fsz < 0x20 || fsz > (1u << 24) ? 0 : fsz);
    fseeko(img.f, fst, SEEK_SET); const std::string cut = path + " is not complete";
    if (t.empty() || fread(t.data(), 1, t.size(), img.f) != t.size() || be32(&t[8]) > t.size() / 12) return cut + ". Copy it again.";
    u64 end = 0; for (u32 i = 0, n = be32(&t[8]); i < n; i++) if (t[12 * i] == 0) end = std::max(end, (u64)be32(&t[12 * i + 4]) + be32(&t[12 * i + 8]));
    fseeko(img.f, 0, SEEK_END); const u64 size = (u64)ftello(img.f);
    if (size < end) return cut + ": it has " + std::to_string(size >> 20) + " MB, the files on the disc reach to " + std::to_string((end + (1 << 20) - 1) >> 20) + " MB. Copy it again.";
    return "";
}

bool Disc::open(const std::string& path) {
    f_ = fopen(path.c_str(), "rb");
    if (!f_) return false;
    u8 h[0x440];
    if (fread(h, 1, sizeof h, f_) != sizeof h) return false;
    u32 fst = be32(h + 0x424), fsz = be32(h + 0x428);
    std::vector<u8> d(fsz);
    fseeko(f_, fst, SEEK_SET);
    if (fread(d.data(), 1, fsz, f_) != fsz) return false;
    u32 n = be32(&d[8]);
    const u8* names = &d[n * 12];
    ents_.resize(n);
    for (u32 i = 0; i < n; i++) {
        u32 no = (d[i * 12 + 1] << 16) | (d[i * 12 + 2] << 8) | d[i * 12 + 3];
        ents_[i] = {d[i * 12] == 1, std::string((const char*)names + no), be32(&d[i * 12 + 4]), be32(&d[i * 12 + 8])};
    }
    walk(0, "");
    return true;
}

void Disc::walk(int i, const std::string& prefix) {
    const Ent& e = ents_[i];
    if (e.dir) {
        std::string np = prefix + (i == 0 ? "" : e.name + "/");
        int j = i + 1, end = e.b;
        while (j < end) {
            walk(j, np);
            j = ents_[j].dir ? (int)ents_[j].b : j + 1;
        }
    } else {
        std::string k = prefix + e.name;
        std::transform(k.begin(), k.end(), k.begin(), ::tolower);
        index_[k] = i;
    }
}

int Disc::entry(const std::string& path) const {
    std::string p = path;
    for (auto& c : p) { if (c == '\\') c = '/'; c = ::tolower(c); }
    while (!p.empty() && p[0] == '/') p.erase(0, 1);
    auto it = index_.find(p);
    return it == index_.end() ? -1 : it->second;
}

std::vector<u8> Disc::read(int ent, u32 off, u32 n) {
    const Ent& e = ents_[ent];
    u32 take = off >= e.b ? 0 : std::min(n, e.b - off);
    std::vector<u8> out(take);
    if (take) { fseeko(f_, (off_t)e.a + off, SEEK_SET); if (fread(out.data(), 1, take, f_) != take) out.clear(); }
    return out;
}
