// disc.h - read-only view of the game disc image (GC .iso / .nkit.iso whose FST is intact)
#pragma once
#include "guest_mem.h"
#include <map>
#include <string>
#include <vector>
class Disc {
public:
    struct Ent { bool dir; std::string name; u32 a, b; };   // file: a = offset, b = length
    bool open(const std::string& path);
    // what is wrong with the image at `path`, as a sentence for the player; "" = it is the disc whose main.dol is the file `dol`
    static std::string problem(const std::string& path, const std::string& dol);
    int entry(const std::string& path) const;                // -1 if absent; case-insensitive, '/' or '\\'
    std::vector<u8> read(int ent, u32 off, u32 n);
    const std::vector<Ent>& ents() const { return ents_; }
    ~Disc();
private:
    FILE* f_ = nullptr;
    std::vector<Ent> ents_;
    std::map<std::string, int> index_;
    void walk(int i, const std::string& prefix);
};
