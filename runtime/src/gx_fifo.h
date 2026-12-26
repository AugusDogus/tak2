// gx_fifo.h - the "GPU" behind the game's FIFO (plan step 5, stage 1).
// With --native-gx the SDK's own GX code runs in the interpreter (as in tools/port/gxprobe.py) and writes GX commands to the write-gather
// pipe at 0xCC008000; the game's inline vertex stores go there too. This class captures those bytes, parses the command stream (CP/XF/BP
// register loads, display-list calls, primitives, with vertex sizes from the CP VCD/VAT registers) and keeps the register state a later
// stage will turn into Aurora calls. Stage 1 only counts: a desync (unknown opcode) is reported, and per-frame statistics are logged.
#pragma once
#include "interp.h"
#include "guest_mem.h"
#include "replay.h"
#include "gx_tex.h"
#include <map>
#include <tuple>
#include <cstdlib>
#include <array>
#include <string>
#include <vector>

class GxFifo {
public:
    struct Sink {   // stage 2 interface: called as commands are decoded (all optional)
        virtual void bp(u32 reg, u32 val) {}
        virtual void xf(u32 addr, const u32* w, int n) {}
        virtual void cp(u32 reg, u32 val) {}
        virtual void draw(int prim, int vat, int count, const u8* data, int vtxsize) {}
        virtual ~Sink() {}
    };
    struct Stats {
        u64 bytes = 0, cmds = 0, bp = 0, xf = 0, cp = 0, dlcalls = 0, draws = 0, verts = 0, bad = 0, copies = 0;
        u64 prims[8] = {};            // (opcode - 0x80) >> 3 -> vertex count
    };
    void attach(GuestMem& mem);
    void set_sink(Sink* s) { sink_ = s; }
    // called once per retrace: returns a one-line summary of what the GPU saw since the last call and resets the frame counters
    std::string end_frame(int frame);
    const Stats& total() const { return total_; }
    u32 cp_reg(u32 r) const { return cp_[r & 0xff]; }
    u32 bp_reg(u32 r) const { return bpv_[r & 0xff]; }
    // parse a buffer as a command stream (used for FIFO bytes and, later, display lists read from guest memory)
    size_t parse(const u8* p, size_t n, GuestMem* mem, int depth);
    int vertex_size(int vat) const;
    int vertex_size_of(int vat) const;

    // ---- translation to Aurora's command stream (stage 2). Aurora's FIFO processor takes the hardware stream with a few differences:
    // no CALL_DL (lists are expanded inline), array bases / texture objects / TLUTs / copy parameters go through GX_AURORA (0x50) sub-commands
    // carrying HOST pointers, display copies are not commands. enable_translate() turns it on; take_output() returns what accumulated.
    void enable_translate(bool on) { xlate_ = on; }
    bool wide_drop_composites = false;   // widescreen: skip the draws that composite an EFB copy over the whole screen (after-image / blur); --wide-effects keeps them
    int wide_w = 640;     // logical frame buffer width (--aspect 16:9 -> 854): XF viewport, scissor, projection and EFB copy rectangles are widened
    gxtex::Manager tex;   // texture dump / replacement (docs/port/textures.md)
    void mute(bool on) { mem_->pipe.mute = on; }   // while on, FIFO writes are dropped (used when a host override is run only to be compared against the interpreted original)
    bool display_keep() const { return display_keep_; }   // the last display copy had no clear bit: the next frame draws over the kept EFB (hardware never clears it otherwise)
    bool take_frame(std::vector<u8>& out);
    // enhanced 'Look' post-process (2026-10-12): where in the taken frame's command bytes the 3D scene is complete (first orthographic draw after
    // perspective draws, or the display copy), in the segment with the most perspective draws; -1 = none. Projection p0..p5 of that scene.
    void set_look(bool on) { look_on_ = on; }
    // 60 fps interpolation (interp.h): the taken frame's position / normal matrix loads (offsets in its bytes; `main` = inside the segment with the most
    // perspective draws)
    void set_interp(bool on) { interp_on_ = on; }
    std::vector<interp::MtxRec>& frame_mtx() { return frame_recs_; }
    std::vector<interp::ArrRec>& frame_arrs() { return frame_arrs_; }
    std::vector<interp::DrawRec>& frame_draws() { return frame_draws_; }
    long look_offset() const { return look_off_; }
    const float* look_proj() const { return look_proj_; }
    // save states: the register files (CP, BP, XF, memory-mapped regs). load() rebuilds the translator state and pushes the whole state to the renderer as a synthetic command stream.
    void dump(BinW& w) const;
    void reset();    // the console was reset: forget half a command, the frame in the making and the hardware registers; the game sets the rest up again
    void resync();   // push the whole register state to the renderer again (after the movie player used the renderer directly: its state must not leak into the game's next frame)
    bool load(BinR& r);   // true if a display copy (frame end) was seen since the last call; moves the bytes out
private:
    std::vector<std::pair<char, int>> seq_;   // TAK2_SEQDBG

    int dbg_frame_ = 0;
    std::map<std::string, int> xfhist_;   // TAK2_XFHIST
    u32 cur_dl_ = 0;   // display list being expanded (interpolation keys)
    struct DrawSig { u64 sig = 0; u32 verts = 0; };   // 60 fps: signature (see the draw opcode) and vertex count (matrix weights) of a draw
    std::vector<DrawSig> dsigs_; u32 dsig0_ = 0;      // of the draws since the last taken frame; dsig0_ = draw index of the first
    std::vector<u32> xfw_;                            // the words of the XF load being parsed
    // TAK2_TEXDBG=FRAME (diagnostic): texture matrices / texcoord arrays / indirect matrices compared between consecutive frames from FRAME
    bool texdbg_on() const { static const int f = getenv("TAK2_TEXDBG") ? atoi(getenv("TAK2_TEXDBG")) : -1; return f >= 0 && dbg_frame_ >= f && dbg_frame_ < f + 16; }
    std::map<std::tuple<u32, u16, int>, std::vector<float>> texdbg_prev_tm_; std::map<u32, u64> texdbg_arr_, texdbg_prev_arr_; std::vector<u32> texdbg_bp_, texdbg_prev_bp_;
    bool interp_on_ = false; std::vector<interp::MtxRec> recs_, frame_recs_; std::vector<interp::ArrRec> arrs_, frame_arrs_; std::vector<interp::DrawRec> draws_, frame_draws_; long seg_start_ = 0, best_lo_ = -1, best_hi_ = -1;
    bool split_ = false, split_frame_ = false;   // split screen: a player's half is being drawn / the finished frame had them
    bool look_on_ = false; long look_off_ = -1, seg_cand_ = -1, best_off_ = -1; int seg_persp_ = 0, best_persp_ = 0; float seg_proj_[6] = {}, best_proj_[6] = {}, look_proj_[6] = {};
    bool xlate_ = false; std::vector<u8> out_; bool frame_done_ = false; bool display_keep_ = false; u32 texdirty_ = 0; u32 tlut_addr_ = 0;
    struct TlutSlot { u32 off; u32 addr; int count; };
    std::vector<u32> tlut_offs_;
    void emit(const u8* p, size_t n) { if (xlate_) out_.insert(out_.end(), p, p + n); }
    void emit_aurora(u16 sub);
    template <class T> void put(T v) { const u8* q = (const u8*)&v; out_.insert(out_.end(), q, q + sizeof v); }
    void w8(u32 v) { out_.push_back((u8)v); }
    void w16(u32 v) { put(bswap16((u16)v)); }
    void w32(u32 v) { put(bswap32(v)); }
    void w64(u64 v) { put(__builtin_bswap64(v)); }
    const void* host_ptr(u32 addr, size_t len);
    void flush_textures();
    void bp_texture_reg(u32 reg, u32 val);
    struct Arr { u32 addr = 0; size_t emitted = 0; } arr_[12];
    void layout(int vat, int idxw[12], int off[12], int nrm_idx_count[1]) const;
    struct Layout { int size = -1; bool known = false; int idxw[12], off[12]; };   // vertex size and where its indices are, for the CP registers as they are
    mutable Layout layouts_[8];
    struct Sum { u32 addr = 0; size_t n = 0; u32 ver = 0; int frame = -1; } sums_[4096];   // checksums of textures and palettes, made once per frame of the game
    int sum_frame_ = 0;
    struct Snap { std::shared_ptr<std::vector<u8>> data; int frame = 0; }; std::map<std::pair<u32, u32>, Snap> snaps_;   // the last copy of each small position array (address, size)
    template <class F> u32 sum(u32 addr, size_t n, F&& make) {
        Sum& s = sums_[((addr >> 5) * 2654435761u ^ (u32)n * 40503u) >> 20]; if (s.addr != addr || s.n != n || s.frame != sum_frame_) s = {addr, n, make(), sum_frame_}; return s.ver; }
    void sync_arrays(const u8* vdata, int count, int vat, int vs);
    int tlut_slot(u32 off);
    void tlut_load(u32 v);
    void emit_tlut(int slot, u32 fmt);
    struct TlutInfo { u32 addr = 0; int count = 0; } tlutinfo_[16]; u32 tlut_dirty_ = 0;
    void drop_pending() { if (mem_) { mem_->pipe.n = 0; mem_->pipe.limit = 4096; } }
    std::map<u32, u32> hw_;           // other memory-mapped registers: reads return the last write
    std::array<u32, 256> cp_{};       // CP registers loaded via 0x08 (8-bit register number)
    u32 bpv_[256] = {};
    u32 bps_[256] = {}; u32 bpmask_ = 0xffffff;   // effective BP register values with the 0xFE write mask applied (what the hardware holds): used for save states
    std::vector<u32> xf_ = std::vector<u32>(0x1100, 0);   // shadow of the XF memory/registers (matrices, lights, viewport, projection, texgen) for save states
    Stats frame_, total_;
    Sink* sink_ = nullptr;
    GuestMem* mem_ = nullptr;
    void flush_pending();
    bool patch_wide_xf(u32 addr, std::vector<u32>& w);
    std::vector<u32> copy_dests_; u32 bound_addr_[8] = {0}; bool proj_unsqueezed_ = false;   // widescreen: textures that are EFB copies, the texture bound to each unit, and whether the original ortho projection is currently loaded
    void set_proj_unsqueezed(bool on);
    bool tiny_tex0() const;
    bool full_width_quad(const u8* v, int count, int vat, int vs) const;
    u32 patch_wide_bp(u32 r, u32 v);
};
