#include "gx_tex.h"
#include <cstdio>
#include <cstring>
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#define STBI_NO_LINEAR
#include "../third_party/stb_image.h"

namespace gxtex {
static void block_dims(unsigned fmt, unsigned& bw, unsigned& bh, unsigned& bytes) {
    switch (fmt) {
        case 0: case 8: bw = 8; bh = 8; bytes = 32; break;               // I4, C4
        case 1: case 2: case 9: bw = 8; bh = 4; bytes = 32; break;       // I8, IA4, C8
        case 6: bw = 4; bh = 4; bytes = 64; break;                       // RGBA8
        case 14: bw = 8; bh = 8; bytes = 32; break;                      // CMPR (4 DXT1 sub blocks of 8 bytes)
        default: bw = 4; bh = 4; bytes = 32; break;                      // IA8, RGB565, RGB5A3, C14X2
    }
}
size_t base_size(unsigned fmt, unsigned w, unsigned h) { unsigned bw, bh, by; block_dims(fmt, bw, bh, by); return (size_t)((w + bw - 1) / bw) * ((h + bh - 1) / bh) * by; }
static inline uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
static inline void put(uint8_t* o, unsigned r, unsigned g, unsigned b, unsigned a) { o[0] = (uint8_t)r; o[1] = (uint8_t)g; o[2] = (uint8_t)b; o[3] = (uint8_t)a; }
static inline unsigned e5(unsigned v) { return v << 3 | v >> 2; }
static inline unsigned e6(unsigned v) { return v << 2 | v >> 4; }
static inline unsigned e4(unsigned v) { return v << 4 | v; }
static inline unsigned e3(unsigned v) { return v << 5 | v << 2 | v >> 1; }
static void rgb565(uint16_t v, uint8_t* o) { put(o, e5(v >> 11 & 31), e6(v >> 5 & 63), e5(v & 31), 255); }
static void rgb5a3(uint16_t v, uint8_t* o) { if (v & 0x8000) put(o, e5(v >> 10 & 31), e5(v >> 5 & 31), e5(v & 31), 255); else put(o, e4(v >> 8 & 15), e4(v >> 4 & 15), e4(v & 15), e3(v >> 12 & 7)); }
static void palent(const uint8_t* pal, unsigned n, unsigned fmt, unsigned idx, uint8_t* o) {
    if (!pal || idx >= n) { put(o, 255, 0, 255, 255); return; }
    uint16_t v = be16(pal + 2 * idx);
    if (fmt == 0) put(o, v & 255, v & 255, v & 255, v >> 8); else if (fmt == 1) rgb565(v, o); else rgb5a3(v, o);
}
bool decode(unsigned fmt, unsigned w, unsigned h, const uint8_t* d, const uint8_t* pal, unsigned palcount, unsigned palfmt, std::vector<uint8_t>& rgba) {
    unsigned bw, bh, by; block_dims(fmt, bw, bh, by);
    if (!w || !h || w > 4096 || h > 4096) return false;
    if (fmt == 7 || fmt == 11 || fmt == 12 || fmt == 13 || fmt == 15 || fmt > 14) return false;
    rgba.assign((size_t)w * h * 4, 0);
    unsigned nbx = (w + bw - 1) / bw, nby = (h + bh - 1) / bh;
    for (unsigned by_ = 0; by_ < nby; by_++) for (unsigned bx = 0; bx < nbx; bx++) {
        const uint8_t* b = d + ((size_t)by_ * nbx + bx) * by;
        for (unsigned ty = 0; ty < bh; ty++) for (unsigned tx = 0; tx < bw; tx++) {
            unsigned x = bx * bw + tx, y = by_ * bh + ty; if (x >= w || y >= h) continue;
            uint8_t px[4] = {0, 0, 0, 255}; unsigned i = ty * bw + tx;
            switch (fmt) {
                case 0: { unsigned v = (b[i >> 1] >> ((i & 1) ? 0 : 4)) & 15; v = e4(v); put(px, v, v, v, v); break; }
                case 1: put(px, b[i], b[i], b[i], b[i]); break;
                case 2: { unsigned v = b[i]; unsigned a = e4(v >> 4), l = e4(v & 15); put(px, l, l, l, a); break; }
                case 3: put(px, b[2 * i + 1], b[2 * i + 1], b[2 * i + 1], b[2 * i]); break;
                case 4: rgb565(be16(b + 2 * i), px); break;
                case 5: rgb5a3(be16(b + 2 * i), px); break;
                case 6: put(px, b[2 * i + 1], b[32 + 2 * i], b[32 + 2 * i + 1], b[2 * i]); break;
                case 8: palent(pal, palcount, palfmt, (b[i >> 1] >> ((i & 1) ? 0 : 4)) & 15, px); break;
                case 9: palent(pal, palcount, palfmt, b[i], px); break;
                case 10: palent(pal, palcount, palfmt, be16(b + 2 * i) & 0x3fff, px); break;
                case 14: {   // 8x8 = four 4x4 DXT1 sub-blocks
                    const uint8_t* sb = b + ((ty >> 2) * 2 + (tx >> 2)) * 8; unsigned c0 = be16(sb), c1 = be16(sb + 2); uint8_t cc[4][4];
                    rgb565((uint16_t)c0, cc[0]); rgb565((uint16_t)c1, cc[1]);
                    if (c0 > c1) { for (int k = 0; k < 3; k++) { cc[2][k] = (2 * cc[0][k] + cc[1][k]) / 3; cc[3][k] = (cc[0][k] + 2 * cc[1][k]) / 3; } cc[2][3] = cc[3][3] = 255; }
                    else { for (int k = 0; k < 3; k++) { cc[2][k] = (cc[0][k] + cc[1][k]) / 2; cc[3][k] = 0; } cc[2][3] = 255; cc[3][3] = 0; }
                    unsigned row = sb[4 + (ty & 3)], sel = (row >> (6 - 2 * (tx & 3))) & 3; memcpy(px, cc[sel], 4); break; }
            }
            memcpy(&rgba[((size_t)y * w + x) * 4], px, 4);
        }
    }
    return true;
}
void encode_rgba8(const uint8_t* rgba, unsigned w, unsigned h, std::vector<uint8_t>& out) {
    unsigned nbx = (w + 3) / 4, nby = (h + 3) / 4; out.assign((size_t)nbx * nby * 64, 0);
    for (unsigned by = 0; by < nby; by++) for (unsigned bx = 0; bx < nbx; bx++) {
        uint8_t* b = &out[((size_t)by * nbx + bx) * 64];
        for (unsigned ty = 0; ty < 4; ty++) for (unsigned tx = 0; tx < 4; tx++) {
            unsigned x = std::min(bx * 4 + tx, w - 1), y = std::min(by * 4 + ty, h - 1); const uint8_t* p = rgba + ((size_t)y * w + x) * 4; unsigned i = ty * 4 + tx;
            b[2 * i] = p[3]; b[2 * i + 1] = p[0]; b[32 + 2 * i] = p[1]; b[32 + 2 * i + 1] = p[2];
        }
    }
}
static uint32_t crc_table[256]; static bool crc_init = false;
static uint32_t crc32(const uint8_t* p, size_t n, uint32_t c = 0) {
    if (!crc_init) { for (uint32_t i = 0; i < 256; i++) { uint32_t v = i; for (int k = 0; k < 8; k++) v = v & 1 ? 0xEDB88320u ^ (v >> 1) : v >> 1; crc_table[i] = v; } crc_init = true; }
    c = ~c; for (size_t i = 0; i < n; i++) c = crc_table[(c ^ p[i]) & 255] ^ (c >> 8); return ~c;
}
static void chunk(FILE* f, const char* type, const std::vector<uint8_t>& data) {
    uint8_t len[4] = {(uint8_t)(data.size() >> 24), (uint8_t)(data.size() >> 16), (uint8_t)(data.size() >> 8), (uint8_t)data.size()}; fwrite(len, 1, 4, f);
    std::vector<uint8_t> t(type, type + 4); t.insert(t.end(), data.begin(), data.end()); fwrite(t.data(), 1, t.size(), f);
    uint32_t c = crc32(t.data(), t.size()); uint8_t cb[4] = {(uint8_t)(c >> 24), (uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c}; fwrite(cb, 1, 4, f);
}
bool write_png(const std::string& path, const uint8_t* rgba, unsigned w, unsigned h) {   // stored (uncompressed) deflate blocks: no zlib dependency
    FILE* f = fopen(path.c_str(), "wb"); if (!f) return false;
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10}; fwrite(sig, 1, 8, f);
    std::vector<uint8_t> ihdr = {(uint8_t)(w >> 24), (uint8_t)(w >> 16), (uint8_t)(w >> 8), (uint8_t)w, (uint8_t)(h >> 24), (uint8_t)(h >> 16), (uint8_t)(h >> 8), (uint8_t)h, 8, 6, 0, 0, 0}; chunk(f, "IHDR", ihdr);
    std::vector<uint8_t> raw; raw.reserve((size_t)(w * 4 + 1) * h);
    for (unsigned y = 0; y < h; y++) { raw.push_back(0); raw.insert(raw.end(), rgba + (size_t)y * w * 4, rgba + (size_t)(y + 1) * w * 4); }
    std::vector<uint8_t> z = {0x78, 0x01}; size_t pos = 0;
    while (pos < raw.size() || raw.empty()) {
        size_t n = std::min<size_t>(65535, raw.size() - pos); bool last = pos + n >= raw.size();
        z.push_back(last ? 1 : 0); z.push_back((uint8_t)n); z.push_back((uint8_t)(n >> 8)); z.push_back((uint8_t)~n); z.push_back((uint8_t)(~n >> 8));
        z.insert(z.end(), raw.begin() + pos, raw.begin() + pos + n); pos += n; if (last) break;
    }
    uint32_t a = 1, b = 0; for (uint8_t v : raw) { a = (a + v) % 65521; b = (b + a) % 65521; }
    uint32_t ad = b << 16 | a; z.push_back(ad >> 24); z.push_back(ad >> 16); z.push_back(ad >> 8); z.push_back(ad);
    chunk(f, "IDAT", z); chunk(f, "IEND", {}); fclose(f); return true;
}
bool read_png(const std::string& path, std::vector<uint8_t>& rgba, unsigned& w, unsigned& h) {
    FILE* f = fopen(path.c_str(), "rb"); if (!f) return false;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET); std::vector<uint8_t> buf(n); bool ok = fread(buf.data(), 1, n, f) == (size_t)n; fclose(f); if (!ok) return false;
    int iw, ih, comp; uint8_t* px = stbi_load_from_memory(buf.data(), (int)buf.size(), &iw, &ih, &comp, 4); if (!px) return false;
    w = iw; h = ih; rgba.assign(px, px + (size_t)iw * ih * 4); stbi_image_free(px); return true;
}
uint64_t hash_texture(unsigned fmt, unsigned w, unsigned h, const uint8_t* data) {
    uint64_t hv = 1469598103934665603ull ^ (fmt << 24 ^ w << 12 ^ h); size_t n = base_size(fmt, w, h); if (n > 0x800000) n = 0x800000;
    size_t i = 0; for (; i + 8 <= n; i += 8) { uint64_t q; memcpy(&q, data + i, 8); hv = (hv ^ q) * 1099511628211ull; hv ^= hv >> 31; }
    for (; i < n; i++) hv = (hv ^ data[i]) * 1099511628211ull; return hv;
}
const Replacement* Manager::lookup(unsigned fmt, unsigned w, unsigned h, uint32_t ver, uint32_t addr, const uint8_t* data, const uint8_t* pal, unsigned palcount, unsigned palfmt, int frame) {
    uint64_t ck = ((uint64_t)addr << 32) ^ ((uint64_t)ver * 0x9E3779B1u) ^ ((uint64_t)w << 8) ^ ((uint64_t)h << 20) ^ fmt, key;
    // paletted textures: the same indices are used with different palettes (tints, intensity masks), so the palette is part of the identity and the cache key
    uint64_t pk = 0; if (pal && palcount) { pk = 1469598103934665603ull; for (unsigned i = 0; i < palcount * 2 && i < 512; i++) pk = (pk ^ pal[i]) * 1099511628211ull; pk ^= palfmt; ck ^= pk * 0x9E3779B97F4A7C15ull; }
    auto it = cache.find(ck);
    if (it != cache.end()) key = it->second; else { key = hash_texture(fmt, w, h, data) ^ pk; cache[ck] = key; }
    char name[32]; snprintf(name, sizeof name, "%016llx", (unsigned long long)key);
    if (!dump_dir.empty() && !seen.count(key)) {
        seen[key] = true; std::vector<uint8_t> rgba;
        if (decode(fmt, w, h, data, pal, palcount, palfmt, rgba)) {
            write_png(dump_dir + "/" + name + ".png", rgba.data(), w, h);
            if (!index) index = fopen((dump_dir + "/index.tsv").c_str(), "a");
            if (index) { fprintf(index, "%s\t%u\t%ux%u\tframe %d\n", name, fmt, w, h, frame); fflush(index); }
        }
    }
    if (repl_dir.empty()) return nullptr;
    auto r = repl.find(key);
    if (r == repl.end()) {
        Replacement rep; std::vector<uint8_t> rgba; unsigned rw, rh;
        if (read_png(repl_dir + "/" + name + ".png", rgba, rw, rh)) { encode_rgba8(rgba.data(), rw, rh, rep.gx); rep.w = rw; rep.h = rh; rep.present = true; }
        if (getenv("TAK2_TEXDBG2")) fprintf(stderr, "[repl] %s %ux%u fmt %u %s\n", name, w, h, fmt, rep.present ? "REPLACED" : "no file");
        r = repl.emplace(key, std::move(rep)).first;
    }
    return r->second.present ? &r->second : nullptr;
}
}
