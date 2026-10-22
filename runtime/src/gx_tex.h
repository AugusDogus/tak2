// gx_tex.h - GameCube texture decoding / PNG writing / texture replacement (docs/port/textures.md)
#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace gxtex {
// size in bytes of the base mip level in GX memory layout
size_t base_size(unsigned fmt, unsigned w, unsigned h);
// decode a GX texture to RGBA8 (row-major, w*h*4). pal/palfmt: 16-bit big-endian palette entries (0 IA8, 1 RGB565, 2 RGB5A3) for the C4/C8/C14X2 formats (may be null)
bool decode(unsigned fmt, unsigned w, unsigned h, const uint8_t* data, const uint8_t* pal, unsigned palcount, unsigned palfmt, std::vector<uint8_t>& rgba);
// encode RGBA8 to GX_TF_RGBA8 (fmt 6): 4x4 tiles, 32 bytes AR then 32 bytes GB
void encode_rgba8(const uint8_t* rgba, unsigned w, unsigned h, std::vector<uint8_t>& out);
bool write_png(const std::string& path, const uint8_t* rgba, unsigned w, unsigned h);
bool read_png(const std::string& path, std::vector<uint8_t>& rgba, unsigned& w, unsigned& h);
uint64_t hash_texture(unsigned fmt, unsigned w, unsigned h, const uint8_t* data);

struct Replacement { std::vector<uint8_t> gx; unsigned w = 0, h = 0; bool present = false; };
struct Manager {
    std::string dump_dir, repl_dir;                       // empty = off
    std::unordered_map<uint64_t, Replacement> repl;       // by content hash (node-stable: the renderer keeps host pointers)
    std::unordered_map<uint64_t, bool> seen;              // hashes already dumped
    std::unordered_map<uint64_t, uint64_t> cache;         // (addr,w,h,fmt,version) -> content hash
    FILE* index = nullptr;
    // returns the replacement for this texture or nullptr; dumps the original once when dumping is on
    const Replacement* lookup(unsigned fmt, unsigned w, unsigned h, uint32_t ver, uint32_t addr, const uint8_t* data, const uint8_t* pal, unsigned palcount, unsigned palfmt, int frame);
    bool active() const { return !dump_dir.empty() || !repl_dir.empty(); }
};
}
