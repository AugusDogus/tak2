#include "gx_fifo.h"
static inline unsigned f2u_i(float f);
#include <algorithm>
#include <cstdio>
#include <cstdlib>

void GxFifo::attach(GuestMem& mem) {
    mem_ = &mem;
    mem.pipe.full = [this] { flush_pending(); };
    mem.mmio_write = [this](u32 a, int, u32 v) { hw_[a & ~3u] = v; };
    mem.mmio_read = [this](u32 a, int n) -> u32 { auto it = hw_.find(a & ~3u); return it == hw_.end() ? 0 : it->second; };
}

static int fmt_size(int f) { return f == 0 || f == 1 ? 1 : f == 2 || f == 3 ? 2 : 4; }
static int col_size(int f) { static const int s[] = {2, 3, 4, 2, 3, 4, 4, 4}; return s[f & 7]; }

int GxFifo::vertex_size(int vat) const { Layout& l = layouts_[vat & 7]; if (l.size < 0) l.size = vertex_size_of(vat); return l.size; }
int GxFifo::vertex_size_of(int vat) const {
    u32 lo = cp_reg(0x50), hi = cp_reg(0x60), a = cp_reg(0x70 + vat), b = cp_reg(0x80 + vat), c = cp_reg(0x90 + vat);
    int sz = 0;
    if (lo & 1) sz += 1;
    for (int i = 0; i < 8; i++) if (lo >> (1 + i) & 1) sz += 1;
    auto idx = [](int mode) { return mode == 2 ? 1 : mode == 3 ? 2 : 0; };
    int pos = lo >> 9 & 3, nrm = lo >> 11 & 3, c0 = lo >> 13 & 3, c1 = lo >> 15 & 3;
    if (pos == 1) sz += ((a & 1) ? 3 : 2) * fmt_size(a >> 1 & 7); else sz += idx(pos);
    if (nrm == 1) { int comps = (a >> 9 & 1) ? 9 : 3; sz += comps * ((a >> 10 & 7) == 1 ? 1 : (a >> 10 & 7) == 3 ? 2 : 4); }
    else if (nrm) sz += idx(nrm) * (((a >> 9 & 1) && (a >> 31 & 1)) ? 3 : 1);
    if (c0 == 1) sz += col_size(a >> 14 & 7); else sz += idx(c0);
    if (c1 == 1) sz += col_size(a >> 18 & 7); else sz += idx(c1);
    // texture coordinate (cnt, fmt) per set from VAT A/B/C
    int cnt[8] = {int(a >> 21 & 1), int(b & 1), int(b >> 9 & 1), int(b >> 18 & 1), int(b >> 27 & 1), int(c >> 5 & 1), int(c >> 14 & 1), int(c >> 23 & 1)};
    int fmt[8] = {int(a >> 22 & 7), int(b >> 1 & 7), int(b >> 10 & 7), int(b >> 19 & 7), int(b >> 28 & 7), int(c >> 6 & 7), int(c >> 15 & 7), int(c >> 24 & 7)};
    for (int i = 0; i < 8; i++) {
        int m = hi >> (2 * i) & 3;
        if (m == 1) sz += (cnt[i] ? 2 : 1) * fmt_size(fmt[i]); else sz += idx(m);
    }
    return sz;
}

// returns bytes consumed; stops (without consuming) at an incomplete command
volatile int g_gx_phase = 0;   // profiling: 1 while the GX command stream is being parsed / translated (read by the pc-sampling thread)
size_t GxFifo::parse(const u8* p, size_t n, GuestMem* mem, int depth) {
    struct PhaseGuard { int prev; PhaseGuard() : prev(g_gx_phase) { g_gx_phase = 1; } ~PhaseGuard() { g_gx_phase = prev; } } phase_guard;
    size_t i = 0;
    auto be32 = [&](size_t o) { return (u32)p[o] << 24 | (u32)p[o + 1] << 16 | (u32)p[o + 2] << 8 | p[o + 3]; };
    while (i < n) {
        u8 op = p[i];
        static const bool trace = getenv("GXTRACE") != nullptr;
        if (trace && depth == 0) { fprintf(stderr, "gx @%zu op %02X:", i, op); for (size_t k = 1; k < 9 && i + k < n; k++) fprintf(stderr, " %02X", p[i + k]); fprintf(stderr, "\n"); }
        if (op == 0x00 || op == 0x44) { i++; continue; }
        if (op == 0x48) { emit(p + i, 1); i++; continue; }
        if (op == 0x08) {
            if (i + 6 > n) break;
            u32 r = p[i + 1], v = be32(i + 2); if (cp_[r] != v) { cp_[r] = v; if (r >= 0x50 && r < 0xA0) for (auto& l : layouts_) l = Layout{}; } frame_.cp++; total_.cp++; if (sink_) sink_->cp(r, v);
            if (xlate_ && r >= 0xA0 && r <= 0xAF) {
                u32 a = v & 0x03ffffffu; int k = r - 0xA0;
                if (k >= 12) {   // matrix arrays (XF indexed loads): small, emit at once
                    size_t sz = 0x10000;
                    if (mem_ && mem_->is_ram(a)) { u32 cm = GuestMem::canon(a); size_t room = GuestMem::kBase + GuestMem::kSpan - cm; if (sz > room) sz = room; }
                    emit_aurora(0x0010 + k); w64((u64)(uintptr_t)host_ptr(a, 4)); w32((u32)sz); w8(0);
                } else { arr_[k].addr = a; arr_[k].emitted = 0; }   // vertex arrays: sized from the indices actually used, emitted at the draw
            } else emit(p + i, 6);
            i += 6; frame_.cmds++; continue;
        }
        if (op == 0x10) {
            if (i + 5 > n) break;
            u32 h = be32(i + 1); int cnt = (h >> 16) + 1; if (i + 5 + (size_t)4 * cnt > n) break;
            std::vector<u32>& w = xfw_; w.resize(cnt); for (int k = 0; k < cnt; k++) w[k] = be32(i + 5 + 4 * k);
            for (int k = 0; k < cnt; k++) { u32 xa = (h & 0xffff) + k; if (xa < xf_.size()) xf_[xa] = w[k]; }
            frame_.xf++; total_.xf++; frame_.cmds++; if (sink_) sink_->xf(h & 0xffff, w.data(), cnt);
            { static const bool hist = getenv("TAK2_XFHIST") != nullptr; if (hist) { u32 xa = h & 0xffff; if (xa < 0x78 || (xa >= 0x400 && xa < 0x460)) xfhist_[(xa >= 0x400 ? "nrm" : "pos") + std::string(" direct xa%") + std::to_string(xa >= 0x400 ? (xa - 0x400) % 9 : xa % 12) + " cnt " + std::to_string(cnt)]++; } }
            if (interp_on_ && xlate_) { u32 xa = h & 0xffff;   // matrix loads for the 60 fps interpolation (interp.h)
                if ((xa < 0x78 && xa % 12 == 0 && cnt == 12) || (xa >= 0x400 && xa < 0x460 && cnt == 9)) { interp::MtxRec rc; rc.off = (u32)out_.size(); rc.dl = cur_dl_; rc.group = (u32)total_.draws; rc.len = 5 + 4 * cnt; rc.xa = (u16)xa; rc.kind = xa >= 0x400; rc.n = (u8)cnt; rc.persp = xf_[0x1026] != 1u;
                    for (int k = 0; k < cnt; k++) memcpy(&rc.v[k], &w[k], 4); recs_.push_back(rc); }
                else if (xa >= 0x600 && xa + cnt <= 0x680 && cnt <= 16) {   // light object words (positions / directions in view space): moved with the camera in the in-between
                    interp::MtxRec rc; rc.off = (u32)out_.size(); rc.dl = cur_dl_; rc.group = (u32)total_.draws; rc.len = 5 + 4 * cnt; rc.xa = (u16)xa; rc.kind = 3; rc.n = (u8)cnt; rc.persp = xf_[0x1026] != 1u;
                    for (int k = 0; k < cnt; k++) memcpy(&rc.v[k], &w[k], 4); recs_.push_back(rc); }
                else if (((xa >= 0x78 && xa < 0x100 && (cnt == 8 || cnt == 12)) || (xa >= 0x500 && xa < 0x600 && cnt == 12)) && (xa - (xa >= 0x500 ? 0x500 : 0)) % 4 == 0) {   // texture matrices
                    // (scrolling water / animated UVs): interpolated halfway too, see interp::build
                    interp::MtxRec rc; rc.off = (u32)out_.size(); rc.dl = cur_dl_; rc.group = (u32)total_.draws; rc.len = 5 + 4 * cnt; rc.xa = (u16)xa; rc.kind = 2; rc.n = (u8)cnt; rc.persp = xf_[0x1026] != 1u;
                    for (int k = 0; k < cnt; k++) memcpy(&rc.v[k], &w[k], 4); recs_.push_back(rc); } }
            if (wide_w > 640 && xlate_ && patch_wide_xf(h & 0xffff, w)) {
                if ((h & 0xffff) <= 0x1026 && (h & 0xffff) + cnt > 0x1020) proj_unsqueezed_ = false;
                std::vector<u8> nb(p + i, p + i + 5); for (int k = 0; k < cnt; k++) { nb.push_back(w[k] >> 24); nb.push_back(w[k] >> 16); nb.push_back(w[k] >> 8); nb.push_back(w[k]); }
                emit(nb.data(), nb.size());
            } else
            emit(p + i, 5 + (size_t)4 * cnt);
            i += 5 + 4 * cnt; continue;
        }
        if (op == 0x20 || op == 0x28 || op == 0x30 || op == 0x38) {
            if (i + 5 > n) break;
            if (mem_) {   // shadow the indexed XF load: index<<16 | (len-1)<<12 | xf address, data from the array registers 0xAC+k / 0xBC+k
                u32 wd = be32(i + 1), ix = wd >> 16, len = ((wd >> 12) & 0xf) + 1, xa = wd & 0xfff; int k = (op - 0x20) >> 3;
                u32 base = cp_[0xAC + k] & 0x03ffffffu, stride = cp_[0xBC + k] & 0xfff, src = base + ix * stride;
                for (u32 j = 0; j < len; j++) if (xa + j < xf_.size() && mem_->is_ram(src + 4 * j)) xf_[xa + j] = mem_->rd32(src + 4 * j);
                { static const bool hist = getenv("TAK2_XFHIST") != nullptr; if (hist) xfhist_[std::string("indexed op ") + std::to_string(op) + " xa%12 " + std::to_string(xa % 12) + " len " + std::to_string(len) + (xa >= 0x400 ? " nrm" : xa < 0x78 ? " pos" : " other")]++; }
                if (interp_on_ && xlate_ && ((op == 0x20 && len == 12 && xa < 0x78) || (op == 0x28 && len == 9 && xa >= 0x400 && xa < 0x460))) {
                    interp::MtxRec rc; rc.off = (u32)out_.size(); rc.dl = cur_dl_; rc.group = (u32)total_.draws; rc.len = 5; rc.xa = (u16)xa; rc.kind = op == 0x28; rc.n = (u8)len; rc.persp = xf_[0x1026] != 1u;
                    for (u32 j = 0; j < len; j++) { u32 v = xf_[xa + j]; memcpy(&rc.v[j], &v, 4); } recs_.push_back(rc); }
                else if (interp_on_ && xlate_ && op == 0x38 && xa >= 0x600 && xa + len <= 0x680 && len <= 16) {   // indexed light object load
                    interp::MtxRec rc; rc.off = (u32)out_.size(); rc.dl = cur_dl_; rc.group = (u32)total_.draws; rc.len = 5; rc.xa = (u16)xa; rc.kind = 3; rc.n = (u8)len; rc.persp = xf_[0x1026] != 1u;
                    for (u32 j = 0; j < len; j++) { u32 v = xf_[xa + j]; memcpy(&rc.v[j], &v, 4); } recs_.push_back(rc); }
                else if (interp_on_ && xlate_ && op == 0x30 && (len == 8 || len == 12) && xa >= 0x78 && xa < 0x100 && xa % 4 == 0) {   // indexed texture matrix load
                    interp::MtxRec rc; rc.off = (u32)out_.size(); rc.dl = cur_dl_; rc.group = (u32)total_.draws; rc.len = 5; rc.xa = (u16)xa; rc.kind = 2; rc.n = (u8)len; rc.persp = xf_[0x1026] != 1u;
                    for (u32 j = 0; j < len; j++) { u32 v = xf_[xa + j]; memcpy(&rc.v[j], &v, 4); } recs_.push_back(rc); }
            }
            emit(p + i, 5); i += 5; frame_.xf++; total_.xf++; frame_.cmds++; continue; }
        if (op == 0x40) {
            if (i + 9 > n) break;
            u32 addr = be32(i + 1), len = be32(i + 5); frame_.dlcalls++; total_.dlcalls++; frame_.cmds++;
            if (mem && depth < 4 && len && len < 0x100000 && mem->is_ram(addr) && mem->is_ram(addr + len - 1)) {
                u32 dl_save = cur_dl_; cur_dl_ = addr; parse(mem->host(GuestMem::canon(addr)), len, mem, depth + 1); cur_dl_ = dl_save;
            }
            i += 9; continue;
        }
        if (op == 0x61) {
            if (i + 5 > n) break;
            static const bool noz = getenv("TAK2_NOZ") != nullptr;   // debug: disable the depth test (hidden-geometry check)
            if (noz && p[i + 1] == 0x40) const_cast<u8*>(p)[i + 4] &= ~1;
            u32 v = be32(i + 1), r = v >> 24; bpv_[r] = v;
            if (r == 0xFE) bpmask_ = v & 0xffffff; else { u32 eff = (bps_[r] & ~bpmask_) | ((v & 0xffffff) & bpmask_); bps_[r] = eff & 0xffffff; bpmask_ = 0xffffff; } frame_.bp++; total_.bp++; frame_.cmds++;
            if (r == 0x52) { frame_.copies++; total_.copies++; }
            if (r >= 0x06 && r <= 0x0E && texdbg_on()) texdbg_bp_.push_back(v);   // TAK2_TEXDBG: indirect texture matrices
            if (r == 0x52 && getenv("TAK2_SEQDBG")) { char c = (v & 0x4000) ? 'D' : 'C'; seq_.push_back({c, 1}); }
            if (r == 0x52 && getenv("TAK2_COPYDBG") && dbg_frame_ >= atoi(getenv("TAK2_COPYDBG")) && dbg_frame_ < atoi(getenv("TAK2_COPYDBG")) + 8) fprintf(stderr, "[copy] f%d draws %llu v %06X clear %06X/%06X src %06X sz %06X\n", dbg_frame_, (unsigned long long)frame_.draws, v & 0xffffff, bpv_[0x4F] & 0xffffff, bpv_[0x50] & 0xffffff, bpv_[0x49] & 0xffffff, bpv_[0x4A] & 0xffffff);
            if (sink_) sink_->bp(r, v);
            if (xlate_) {
                if (r >= 0x80 && r <= 0xBF) bp_texture_reg(r, v);
                if (r == 0x52 && (v & 0x4000)) {   // display copy: the frame is complete (Aurora presents at end_frame), or the game clears before it draws
                    const u32 src = bpv_[0x49], sz = bpv_[0x4A], h = (sz >> 10 & 0x3ff) + 1; const bool view = (sz & 0x3ff) + 1 == 640 && h < 480;   // the half of one player in a split screen
                    if (!view) split_frame_ = split_; else if (split_) { frame_done_ = true; }   // the second half goes on with the picture of the first
                    if (!(view && split_)) {
                        if ((look_on_ || interp_on_) && seg_persp_ > best_persp_) { best_persp_ = seg_persp_; best_off_ = seg_cand_ >= 0 ? seg_cand_ : (long)out_.size(); memcpy(best_proj_, seg_proj_, sizeof best_proj_); best_lo_ = seg_start_; best_hi_ = (long)out_.size(); }
                        seg_persp_ = 0; seg_cand_ = -1; seg_start_ = (long)out_.size(); frame_done_ = true;
                    }
                    split_ = view;
                    // the clear bit clears the EFB in-stream (Aurora display_copy_clear) and decides whether the next frame starts from a cleared EFB; the copy itself is not needed.
                    // Without it a kept EFB is never cleared (the smear). TAK2_EFB_KEEP=0: clear every frame (the behaviour before 2026-10-05)
                    static const bool keep_on = !getenv("TAK2_EFB_KEEP") || atoi(getenv("TAK2_EFB_KEEP")) != 0; display_keep_ = keep_on && (v & 0x800) == 0;
                    if (keep_on && (v & 0x800)) { emit_aurora(0x0035); w32(0); w32(view ? src >> 10 & 0x3ff : 0); w32(view ? (u32)wide_w : 0); w32(view ? h : 0); emit(p + i, 5); }   // the rectangle to clear; empty = everything
                }
                else if (r == 0x52) {   // texture copy (render to texture): hand Aurora the source rectangle, destination format and host destination
                    u32 src = bpv_[0x49], sz = bpv_[0x4A];
                    if (wide_w > 640) { src = patch_wide_bp(0x49, src) & 0xffffff; sz = patch_wide_bp(0x4A, sz) & 0xffffff; }   // the copy covers the widened view too
                    u32 w = (sz & 0x3ff) + 1, h = (sz >> 10 & 0x3ff) + 1, fmt = (v >> 4 & 7) | ((v >> 3 & 1) << 3);
                    u32 dest = (bpv_[0x4B] & 0x1fffff) << 5;
                    if (wide_w > 640 && std::find(copy_dests_.begin(), copy_dests_.end(), dest) == copy_dests_.end()) copy_dests_.push_back(dest);
                    emit_aurora(0x0035); w32(src & 0x3ff); w32(src >> 10 & 0x3ff); w32(w); w32(h);
                    emit_aurora(0x0036); w32(w); w32(h); w32(fmt); w8(v >> 9 & 1);
                    emit_aurora(0x0037); w64((u64)(uintptr_t)host_ptr(dest, 4));
                    emit(p + i, 5);
                } else { if (r == 0x64) tlut_addr_ = v; if (wide_w > 640 && (r == 0x20 || r == 0x21 || r == 0x49 || r == 0x4A)) { u8 nb[5] = {0x61, 0, 0, 0, 0}; u32 nv = patch_wide_bp(r, v); nb[1] = nv >> 24; nb[2] = nv >> 16; nb[3] = nv >> 8; nb[4] = nv; emit(nb, 5); } else emit(p + i, 5); if (r == 0x65) { /* TLUT load */ }
                       if (r == 0x65) tlut_load(v); }
            }
            i += 5; continue;
        }
        if (op >= 0x80 && op <= 0xBF) {   // 0x80-0xBF: vat in the low 3 bits, primitive in the next 5
            if (i + 3 > n) break;
            int vat = op & 7, cnt = p[i + 1] << 8 | p[i + 2], vs = vertex_size(vat);
            if (i + 3 + (size_t)cnt * vs > n) break;
            static const int dbgf = getenv("TAK2_DRAWDBG") ? atoi(getenv("TAK2_DRAWDBG")) : -1;
            if (dbgf >= 0 && dbg_frame_ >= dbgf && dbg_frame_ < dbgf + 4 && getenv("TAK2_DRAWDUMP")) { fprintf(stderr, "[vtx] f%d:", dbg_frame_); for (int q = 0; q < vs * 4 && q < 64; q++) fprintf(stderr, " %02X", p[i + 3 + q]); fprintf(stderr, "\n");
                if (((cp_reg(0x50) >> 9) & 3) == 3 && mem_) { u32 pa = arr_[0].addr, ps = cp_reg(0xB0) & 0xff; fprintf(stderr, "[vtx]   pos array %08X stride %u:", pa, ps); for (int v = 0; v < 4; v++) { int pi = (p[i + 3 + v * vs] << 8) | p[i + 3 + v * vs + 1]; u32 a0 = pa + pi * ps; if (!mem_->is_ram(a0)) { fprintf(stderr, " (unmapped)"); continue; } float fx, fy; u32 wx = mem_->rd32(a0), wy = mem_->rd32(a0 + 4); memcpy(&fx, &wx, 4); memcpy(&fy, &wy, 4); fprintf(stderr, " (%g,%g)", fx, fy); } fprintf(stderr, "\n"); }
                if (((cp_reg(0x50) >> 13) & 3) == 3 && mem_) { int cidx = (p[i + 3 + (((cp_reg(0x50) >> 9) & 3) == 3 ? 2 : 0) + 0 + (cp_reg(0x50) & 1) ] << 8) | p[i + 3 + 3]; (void)cidx; u32 ca = arr_[2].addr, cs = cp_reg(0xB2) & 0xff; fprintf(stderr, "[vtx]   color array %08X stride %u first color idx16 -> ", ca, cs); int ci = (p[i + 3 + 2] << 8) | p[i + 3 + 3]; if (mem_->is_ram(ca + ci * cs)) fprintf(stderr, "%08X\n", mem_->rd32(ca + ci * cs)); else fprintf(stderr, "(unmapped)\n"); } }
            if (dbgf >= 0 && dbg_frame_ >= dbgf && dbg_frame_ < dbgf + 4 && getenv("TAK2_DRAWDUMP")) { fprintf(stderr, "[xf]  scissor %06X/%06X vp:", bpv_[0x20] & 0xffffff, bpv_[0x21] & 0xffffff); for (int q = 0x101A; q <= 0x1026; q++) { float f; u32 w = xf_[q]; memcpy(&f, &w, 4); fprintf(stderr, " %g", f); } fprintf(stderr, " pos0:"); for (int q = 0; q < 12; q++) { float f; u32 w = xf_[q]; memcpy(&f, &w, 4); fprintf(stderr, " %g", f); } fprintf(stderr, "\n"); }
            if (dbgf >= 0 && dbg_frame_ >= dbgf && dbg_frame_ < dbgf + 4) fprintf(stderr, "[draw] f%d #%d op %02X cnt %d vs %d vcd %08X/%08X vat %08X/%08X/%08X zmode %06X genmode %06X cmode0 %06X pe %06X tev0 %06X/%06X tex0 %08X %ux%u fmt %u kcol %06X/%06X clear %06X/%06X\n", dbg_frame_, (int)frame_.draws, op, cnt, vs, cp_reg(0x50), cp_reg(0x60), cp_reg(0x70 + vat), cp_reg(0x80 + vat), cp_reg(0x90 + vat), bpv_[0x40] & 0xffffff, bpv_[0] & 0xffffff, bpv_[0x41] & 0xffffff, bpv_[0x43] & 0xffffff, bpv_[0xC0] & 0xffffff, bpv_[0xC1] & 0xffffff, ((bpv_[0x94] & 0x1fffff) << 5), (bpv_[0x88] & 0x3ff) + 1, (bpv_[0x88] >> 10 & 0x3ff) + 1, bpv_[0x88] >> 20 & 0xf, bpv_[0xE0] & 0xffffff, bpv_[0xE1] & 0xffffff, bps_[0x4F] & 0xffffff, bps_[0x50] & 0xffffff);
            static int dl_f0 = -1, dl_step = 0; static bool dl_init = false;
            if (!dl_init) { dl_init = true; if (const char* dl = getenv("TAK2_DRAWLIMIT")) sscanf(dl, "%d:%d", &dl_f0, &dl_step); }   // debug: from frame F0 draw only the first (frame-F0)*STEP draws of each frame (bisect which draw paints a bad surface)
            bool dl_skip = dl_f0 >= 0 && dbg_frame_ >= dl_f0 && (long)frame_.draws >= (long)(dbg_frame_ - dl_f0) * dl_step;
            { static const char* pj = getenv("TAK2_PROJLOG"); if (pj && dbg_frame_ == atoi(pj) && xf_[0x1026] != 1u) { static bool done = false; if (!done) { done = true; float f[6]; for (int q = 0; q < 6; q++) { u32 w = xf_[0x1020 + q]; memcpy(&f[q], &w, 4); } fprintf(stderr, "[proj] f%d persp p0 %.5f p1 %.5f p2 %.5f p3 %.5f p4 %.5f p5 %.5f aspect p2/p0 %.4f\n", dbg_frame_, f[0], f[1], f[2], f[3], f[4], f[5], f[2] / f[0]); } } }   // test: the first perspective projection of a frame
            if (xlate_ && !dl_skip && (look_on_ || interp_on_)) {   // Look split point (see look_offset) / main segment (interpolation)
                if (xf_[0x1026] != 1u) { seg_persp_++; for (int q = 0; q < 6; q++) { u32 w = xf_[0x1020 + q]; memcpy(&seg_proj_[q], &w, 4); } if (wide_w > 640 && seg_proj_[0] != 0.f && std::fabs(seg_proj_[2] / seg_proj_[0] - 4.f / 3.f) < 0.02f) seg_proj_[0] /= (float)wide_w / 640.f; }   // widescreen: a 4:3 projection reaches the renderer with x scale / k (patch_wide_xf)
                else if (seg_persp_ > 0 && seg_cand_ < 0) seg_cand_ = (long)out_.size();
            }
            if (xlate_ && !dl_skip) {
                flush_textures(); sync_arrays(p + i + 3, cnt, vat, vs);
                if (wide_w > 640) {   // a draw that samples an EFB copy (the dream blur / mirror composite) must cover the whole wide frame: use the unsqueezed orthographic projection for it
                    bool uses_copy = false; for (int m2 = 0; m2 < 8 && !uses_copy; m2++) if (bound_addr_[m2]) uses_copy = std::find(copy_dests_.begin(), copy_dests_.end(), bound_addr_[m2]) != copy_dests_.end();
                    bool comp = uses_copy && xf_[0x1026] == 1u;
                    if (!comp && xf_[0x1026] == 1u && ((cp_reg(0x60) & 0xffff) == 0 || tiny_tex0()) && full_width_quad(p + i + 3, cnt, vat, vs)) comp = true;   // untextured full-width ortho quads (fades, flashes, hint bands) must cover the extra side areas too
                    if (uses_copy && comp && wide_drop_composites) { frame_.draws++; total_.draws++; i += 3 + (size_t)cnt * vs; continue; }   // --aspect default: the full-screen after-image composites do not line up with the wider view: drop them
                    set_proj_unsqueezed(comp);
                }
                if (interp_on_ && xf_[0x1026] != 1u) { u32 vcd = cp_reg(0x50), va = cp_reg(0x70 + vat);   // 60 fps step 3b: draws with inline (direct) positions
                    if (((vcd >> 9) & 3) == 1) { interp::DrawRec dr; dr.off = (u32)out_.size() + 3; dr.count = (u32)cnt; dr.vs = (u32)vs; dr.posoff = (u32)__builtin_popcount(vcd & 0x1ff); dr.fmt = (u8)(va >> 1 & 7); dr.comps = (va & 1) ? 3 : 2; draws_.push_back(dr); } }
                emit(p + i, 3 + (size_t)cnt * vs);
            }
            { static const char* sq = getenv("TAK2_SEQDBG"); if (sq) { char c = xf_[0x1026] == 1u ? 'O' : 'P'; if (((bpv_[0x40] & 1) == 0) && c == 'O') c = 'o'; if (seq_.empty() || seq_.back().first != c) seq_.push_back({c, 1}); else seq_.back().second++; } }   // debug: per-frame draw sequence (P perspective, O ortho with depth test, o ortho without, C texture copy)
            if (interp_on_ && xlate_) {   // 60 fps: what this draw draws (display list, primitive, format, count, position / texcoord arrays, texture 0): matrices are
                // matched to the previous tick's matrices of draws with the same signature (interp::SigPrev), not by load order (CPU-stream loads vary in number)
                u64 hs = 1469598103934665603ull; auto mix = [&](u64 v) { hs = (hs ^ v) * 0x9E3779B97F4A7C15ull; hs ^= hs >> 32; };   // by words: 20,000 draws in a tick
                mix(cur_dl_); mix(op & 0xf8); mix(vat); mix(cnt); mix(cp_reg(0x50)); mix(cp_reg(0x60)); mix(arr_[0].addr); mix(arr_[4].addr); mix(bps_[0x94]);
                const u32 di = (u32)total_.draws - dsig0_; if (di >= dsigs_.size()) dsigs_.resize(di + 1); dsigs_[di] = {hs, (u32)cnt}; }
            frame_.draws++; total_.draws++; frame_.verts += cnt; total_.verts += cnt; frame_.prims[(op - 0x80) >> 3] += cnt; frame_.cmds++;
            if (sink_) sink_->draw(op & 0xf8, vat, cnt, p + i + 3, vs);
            i += 3 + (size_t)cnt * vs; continue;
        }
        // unknown opcode: skip a byte and count it (a desync shows up as a growing `bad`)
        frame_.bad++; total_.bad++; i++;
    }
    return i;
}

void GxFifo::flush_pending() {
    if (!mem_) return;
    auto& p = mem_->pipe; const size_t used = parse(p.buf.data(), p.n, mem_, 0);
    frame_.bytes += used; total_.bytes += used;
    p.n -= used; memmove(p.buf.data(), p.buf.data() + used, p.n); p.limit = p.n + 4096;   // what is left is the start of a command that is not complete yet
}

std::string GxFifo::end_frame(int frame) {
    dbg_frame_ = frame + 1;
    flush_pending();
    { static const char* sq = getenv("TAK2_SEQDBG"); if (sq && frame % atoi(sq) < 2 && !seq_.empty()) { std::string o; for (auto& e : seq_) { o += e.first; if (e.second > 1) o += std::to_string(e.second); o += ' '; } fprintf(stderr, "[seq] f%d %s\n", frame, o.c_str()); } seq_.clear(); }
    char b[256];
    static const char* pn[] = {"quads", "?", "tris", "strip", "fan", "lines", "lstrip", "points"};
    std::string pr;
    for (int k = 0; k < 8; k++) if (frame_.prims[k]) { snprintf(b, sizeof b, " %s=%llu", pn[k], (unsigned long long)frame_.prims[k]); pr += b; }
    snprintf(b, sizeof b, "gx frame %d: %llu bytes, %llu cmds, bp %llu xf %llu cp %llu dl %llu, draws %llu verts %llu copies %llu bad %llu;%s", frame,
             (unsigned long long)frame_.bytes, (unsigned long long)frame_.cmds, (unsigned long long)frame_.bp, (unsigned long long)frame_.xf, (unsigned long long)frame_.cp,
             (unsigned long long)frame_.dlcalls, (unsigned long long)frame_.draws, (unsigned long long)frame_.verts, (unsigned long long)frame_.copies, (unsigned long long)frame_.bad, pr.c_str());
    frame_ = Stats();
    return b;
}

void GxFifo::emit_aurora(u16 sub) { w8(0x50); w16(sub); }
const void* GxFifo::host_ptr(u32 addr, size_t len) {
    u32 c = GuestMem::canon(addr);
    if (!c || !mem_) return nullptr;
    return mem_->host(c);
}
bool GxFifo::take_frame(std::vector<u8>& out) {
    if (!frame_done_) return false;
    look_off_ = look_on_ ? best_off_ : -1; memcpy(look_proj_, best_proj_, sizeof look_proj_); best_off_ = -1; best_persp_ = 0; seg_persp_ = 0; seg_cand_ = -1;
    { static const bool hist = getenv("TAK2_XFHIST") != nullptr; static int nf = 0; if (hist && ++nf % 60 == 30) { for (auto& kv : xfhist_) fprintf(stderr, "[xfhist] %s: %d\n", kv.first.c_str(), kv.second); } xfhist_.clear(); }
    if (texdbg_on()) {   // TAK2_TEXDBG=FRAME: per frame from FRAME (8 frames): what of the texturing changes between consecutive game frames
        std::map<std::tuple<u32, u16, int>, std::vector<float>> tm; std::map<std::pair<u32, u16>, int> ord; int tmain = 0;
        for (auto& r : recs_) if (r.kind == 2) { bool m = (long)r.off >= best_lo_ && (long)r.off < best_hi_; tmain += m; tm[{r.dl, r.xa, ord[{r.dl, r.xa}]++}] = std::vector<float>(r.v, r.v + r.n); }
        int tch = 0, tsame = 0, tnew = 0; std::string ex;
        for (auto& kv : tm) { auto it = texdbg_prev_tm_.find(kv.first); if (it == texdbg_prev_tm_.end()) { tnew++; continue; } if (it->second == kv.second) { tsame++; continue; } tch++;
            if (ex.size() < 600) { char b[200]; const auto& a = it->second; const auto& c = kv.second; snprintf(b, sizeof b, " [dl %08X xa %02X: t %.4f %.4f -> %.4f %.4f, m00 %.4f -> %.4f]", std::get<0>(kv.first), std::get<1>(kv.first), a[3], a[7], c[3], c[7], a[0], c[0]); ex += b; } }
        int ach = 0, asame = 0, anew = 0; for (auto& kv : texdbg_arr_) { auto it = texdbg_prev_arr_.find(kv.first); if (it == texdbg_prev_arr_.end()) anew++; else if (it->second == kv.second) asame++; else ach++; }
        int bch = texdbg_bp_ != texdbg_prev_bp_;
        if (recs_.size() || texdbg_arr_.size()) fprintf(stderr, "[texdbg] f%d texture matrices %zu (main %d): changed %d same %d new %d; texcoord arrays %zu: changed %d same %d new %d; indirect matrix writes %zu changed %d;%s\n",
                dbg_frame_, tm.size(), tmain, tch, tsame, tnew, texdbg_arr_.size(), ach, asame, anew, texdbg_bp_.size(), bch, ex.c_str());
        texdbg_prev_tm_.swap(tm); texdbg_prev_arr_.swap(texdbg_arr_); texdbg_arr_.clear(); texdbg_prev_bp_.swap(texdbg_bp_); texdbg_bp_.clear(); }
    for (auto& r : recs_) { const u32 di = r.group - dsig0_; r.sig = di < dsigs_.size() ? dsigs_[di].sig : 0; }
    { std::vector<u32> upto(dsigs_.size() + 1, 0); for (size_t k = 0; k < dsigs_.size(); k++) upto[k + 1] = upto[k] + dsigs_[k].verts;   // vertices of the draws before draw k
      auto before = [&](u32 g) { return upto[std::min<size_t>(g - dsig0_, dsigs_.size())]; };
      auto add = [&](size_t j, u32 g_end) { recs_[j].verts = before(g_end) - before(recs_[j].group); };
      std::map<u16, size_t> last; for (size_t i = 0; i < recs_.size(); i++) { if (recs_[i].kind != 0) continue;   // vertex weight of each position load
        auto lt = last.find(recs_[i].xa); if (lt != last.end()) add(lt->second, recs_[i].group); last[recs_[i].xa] = i; }
      for (auto& kv : last) recs_[kv.second].verts = upto.back() - before(recs_[kv.second].group); }
    dsigs_.clear(); dsig0_ = (u32)total_.draws;
    if (split_frame_) { recs_.clear(); arrs_.clear(); draws_.clear(); }   // two cameras in one picture: the in-between pictures know only one, so a split screen has none
    frame_recs_.swap(recs_); recs_.clear(); for (auto& r : frame_recs_) r.main = (long)r.off >= best_lo_ && (long)r.off < best_hi_;
    frame_arrs_.swap(arrs_); arrs_.clear(); for (auto& r : frame_arrs_) r.main = (long)r.off >= best_lo_ && (long)r.off < best_hi_;
    frame_draws_.swap(draws_); draws_.clear(); for (auto& r : frame_draws_) r.main = (long)r.off >= best_lo_ && (long)r.off < best_hi_; best_lo_ = best_hi_ = -1; seg_start_ = 0;
    sum_frame_++; if (sum_frame_ % 256 == 0) for (auto it = snaps_.begin(); it != snaps_.end();) if (sum_frame_ - it->second.frame > 256) it = snaps_.erase(it); else ++it;
    frame_done_ = false; out.swap(out_); out_.clear(); out_.reserve(out.size() + out.size() / 4); return true;
}
int GxFifo::tlut_slot(u32 off) {
    for (size_t k = 0; k < tlut_offs_.size(); k++) if (tlut_offs_[k] == off) return (int)k;
    if (tlut_offs_.size() >= 16) return -1;
    tlut_offs_.push_back(off); return (int)tlut_offs_.size() - 1;
}
void GxFifo::tlut_load(u32 v) {
    u32 off = v & 0x3ff, cnt = (v >> 10 & 0x3ff);
    int slot = tlut_slot(off);
    u32 addr = (tlut_addr_ & 0x1fffff) << 5;
    if (slot < 0) return;
    tlutinfo_[slot] = {addr, (int)cnt * 16};
    tlut_dirty_ |= 1u << slot;
    texdirty_ |= 0xff;   // textures sampling this palette must be re-bound (the palette contents changed under them)
}
void GxFifo::bp_texture_reg(u32 reg, u32 val) {
    u32 idx = (reg & 3) + (reg >= 0xA0 ? 4 : 0);
    texdirty_ |= 1u << idx;
}
// Emit a TEXOBJ for every texture map whose registers changed since the last draw (Aurora resets a slot's size on every Image0 write and
// needs the host pointer, which the hardware registers cannot carry).
void GxFifo::flush_textures() {
    for (int m = 0; m < 8; m++) {
        if (!(texdirty_ >> m & 1)) continue;
        texdirty_ &= ~(1u << m);
        u32 base = m < 4 ? 0x80 : 0xA0, k = m & 3;
        u32 mode0 = bpv_[base + k], mode1 = bpv_[base + 4 + k], img0 = bpv_[base + 8 + k], img3 = bpv_[base + 0x14 + k], tl = bpv_[base + 0x18 + k];
        u32 w = (img0 & 0x3ff) + 1, h = (img0 >> 10 & 0x3ff) + 1, fmt = img0 >> 20 & 0xf;
        u32 addr = (img3 & 0x1fffff) << 5;
        if (wide_w > 640 && w == 640 && std::find(copy_dests_.begin(), copy_dests_.end(), addr) != copy_dests_.end()) w = (u32)wide_w;   // a render-to-texture target that now holds the widened view
        if (!img0 && !img3) continue;
        bool ci = fmt == 8 || fmt == 9 || fmt == 10;
        int tslot = 0;
        if (ci) {
            tslot = tlut_slot(tl & 0x3ff);
            if (tslot < 0) tslot = 0;
            // make sure Aurora has the TLUT before the texture that uses it
            if (tlutinfo_[tslot].addr) emit_tlut(tslot, tl >> 10 & 3);
        }
        bound_addr_[m] = addr;
        const void* data = host_ptr(addr, 32);
        if (!data) continue;
        u32 minf = mode0 >> 5 & 7; bool mips = minf == 1 || minf == 2 || minf == 5 || minf == 6;
        // Aurora only re-reads a slot when its parameters change; games rewrite texture memory in place (streaming, render-to-texture reuse), so fold a
        // sampled checksum of the texel data into the data version (a changed texture then rebinds and re-hashes its content).
        { static const int texdbg = getenv("TAK2_TEXDBG") ? atoi(getenv("TAK2_TEXDBG")) : -1; if (texdbg >= 0 && dbg_frame_ >= texdbg && dbg_frame_ < texdbg + 4) fprintf(stderr, "[tex] f%d #%d map %d fmt %u %ux%u addr %08X tlut %d mips %d mode0 %06X\n", dbg_frame_, (int)frame_.draws, m, fmt, w, h, addr, tslot, (int)mips, mode0 & 0xffffff); }
        u32 ver = 0;
        { static const int bpp4[16] = {4, 8, 8, 16, 16, 16, 32, 0, 4, 8, 16, 0, 0, 0, 4, 0};   // bits per texel by GX format
          size_t nbytes = (size_t)((w + 7) & ~7u) * ((h + 7) & ~7u) * (bpp4[fmt] ? bpp4[fmt] : 16) / 8; if (nbytes > 0x400000) nbytes = 0x400000;
          ver = sum(addr, nbytes, [&] { const u32* wp = (const u32*)data; size_t nw = nbytes / 4, step = nw > 192 ? nw / 192 : 1; u32 hsh = 2166136261u;
              for (size_t k = 0; k < nw; k += step) hsh = (hsh ^ wp[k]) * 16777619u; return hsh ? hsh : 1; }); }
        if (tex.active()) {   // texture dump / replacement: the original data is identified by a hash of its base level
            const u8* pal = nullptr; unsigned pcount = 0, pfmt = tl >> 10 & 3;
            if (ci && tlutinfo_[tslot].addr) { pal = (const u8*)host_ptr(tlutinfo_[tslot].addr, 32); pcount = tlutinfo_[tslot].count ? tlutinfo_[tslot].count : 16; }
            if (const gxtex::Replacement* rp = tex.lookup(fmt, w, h, ver, addr, (const u8*)data, pal, pcount, pfmt, dbg_frame_)) {
                emit_aurora(0x0030); w8(m); w64((u64)(uintptr_t)rp->gx.data()); w32(rp->w); w32(rp->h); w32(6); w32(0); w8(0); w32(0); w32(ver ^ 0x5bd1e995u); continue;
            }
        }
        emit_aurora(0x0030); w8(m); w64((u64)(uintptr_t)data); w32(w); w32(h); w32(fmt); w32(tslot); w8(mips); w32(0); w32(ver);
    }
}
void GxFifo::emit_tlut(int slot, u32 fmt) {
    auto& t = tlutinfo_[slot];
    const void* d = host_ptr(t.addr, 32);
    if (!d) return;
    const int n = t.count ? t.count : 16;
    const u32 ver = sum(t.addr, (size_t)n * 2 + 1, [&] { const u16* pw = (const u16*)d; u32 h = 2166136261u; for (int k = 0; k < n; k++) h = (h ^ pw[k]) * 16777619u; return h ? h : 1; });   // palettes are rewritten in place: version = content checksum
    emit_aurora(0x0031); w8(slot); w64((u64)(uintptr_t)d); w32(fmt); w16(t.count ? t.count : 16); w32(0); w32(ver);
}

// Per-vertex layout in hardware order: for each array slot k (0 pos, 1 nrm, 2 clr0, 3 clr1, 4-11 tex0-7) the index width (0 = not indexed) and the
// byte offset inside the vertex.
void GxFifo::layout(int vat, int idxw[12], int off[12], int nrm_idx_count[1]) const {
    u32 lo = cp_reg(0x50), hi = cp_reg(0x60), a = cp_reg(0x70 + vat), b = cp_reg(0x80 + vat), cc = cp_reg(0x90 + vat);
    int o = 0;
    if (lo & 1) o += 1;
    for (int i = 0; i < 8; i++) if (lo >> (1 + i) & 1) o += 1;
    for (int k = 0; k < 12; k++) idxw[k] = 0, off[k] = 0;
    auto idx = [](int mode) { return mode == 2 ? 1 : mode == 3 ? 2 : 0; };
    int mode[12] = {int(lo >> 9 & 3), int(lo >> 11 & 3), int(lo >> 13 & 3), int(lo >> 15 & 3)};
    for (int i = 0; i < 8; i++) mode[4 + i] = hi >> (2 * i) & 3;
    nrm_idx_count[0] = ((a >> 9 & 1) && (a >> 31 & 1)) ? 3 : 1;
    int cnt[8] = {int(a >> 21 & 1), int(b & 1), int(b >> 9 & 1), int(b >> 18 & 1), int(b >> 27 & 1), int(cc >> 5 & 1), int(cc >> 14 & 1), int(cc >> 23 & 1)};
    int fmt[8] = {int(a >> 22 & 7), int(b >> 1 & 7), int(b >> 10 & 7), int(b >> 19 & 7), int(b >> 28 & 7), int(cc >> 6 & 7), int(cc >> 15 & 7), int(cc >> 24 & 7)};
    for (int k = 0; k < 12; k++) {
        int sz = 0;
        if (mode[k] == 1) {
            if (k == 0) sz = ((a & 1) ? 3 : 2) * fmt_size(a >> 1 & 7);
            else if (k == 1) sz = ((a >> 9 & 1) ? 9 : 3) * ((a >> 10 & 7) == 1 ? 1 : (a >> 10 & 7) == 3 ? 2 : 4);
            else if (k == 2) sz = col_size(a >> 14 & 7);
            else if (k == 3) sz = col_size(a >> 18 & 7);
            else sz = (cnt[k - 4] ? 2 : 1) * fmt_size(fmt[k - 4]);
        } else if (mode[k]) { idxw[k] = idx(mode[k]); sz = idxw[k] * (k == 1 ? nrm_idx_count[0] : 1); off[k] = o; }
        o += sz;
    }
}
// Make sure Aurora knows every indexed vertex array this draw reads, sized to the largest index in the vertex data.
void GxFifo::sync_arrays(const u8* vdata, int count, int vat, int vs) {
    Layout& lay = layouts_[vat & 7]; if (!lay.known) { int nc[1]; layout(vat, lay.idxw, lay.off, nc); lay.known = true; }
    const int *idxw = lay.idxw, *off = lay.off;
    for (int k = 0; k < 12; k++) {
        if (!idxw[k] || !arr_[k].addr) continue;
        u32 mx = 0;
        const u8* q = vdata + off[k];
        if (idxw[k] == 1) { for (int v = 0; v < count; v++, q += vs) mx = std::max<u32>(mx, *q); }
        else for (int v = 0; v < count; v++, q += vs) { u16 ix; memcpy(&ix, q, 2); mx = std::max<u32>(mx, bswap16(ix)); }
        u32 stride = cp_reg(0xB0 + k) & 0xff; if (!stride) stride = 4;
        size_t need = ((size_t)(mx + 1) * stride + 0xfff) & ~(size_t)0xfff;
        if (k >= 4 && texdbg_on() && mem_ && mem_->is_ram(arr_[k].addr) && !texdbg_arr_.count(arr_[k].addr)) {   // TAK2_TEXDBG: texture coordinate arrays (CPU-scrolled UVs?)
            std::vector<u8> b((size_t)(mx + 1) * stride); mem_->read_bytes(arr_[k].addr, b.data(), b.size()); u64 hsh = 1469598103934665603ull; for (u8 c : b) hsh = (hsh ^ c) * 1099511628211ull;
            texdbg_arr_[arr_[k].addr] = hsh; }
        if (need > arr_[k].emitted) {
            size_t room = 0;
            if (mem_ && mem_->is_ram(arr_[k].addr)) { u32 cm = GuestMem::canon(arr_[k].addr); room = GuestMem::kBase + GuestMem::kSpan - cm; }
            if (need > room) need = room;
            if (!need) continue;
            static const bool dbg = getenv("TAK2_ARRDBG") != nullptr;
            if (dbg) fprintf(stderr, "[arr] slot %d addr %08X need %zu (max idx %u stride %u)\n", k, arr_[k].addr, need, mx, stride);
            arr_[k].emitted = need;
            if (interp_on_ && k == 0 && need <= (size_t)(getenv("TAK2_INTERP_ARRMAX") ? atoi(getenv("TAK2_INTERP_ARRMAX")) : 0x40000) && mem_) {   // 60 fps step 3: snapshot small position arrays (skinned characters, particles); level geometry is larger and static
                u32 va = cp_reg(0x70 + vat); interp::ArrRec ar; ar.off = (u32)out_.size(); ar.group = (u32)total_.draws; ar.addr = arr_[k].addr; ar.size = (u32)need; ar.stride = stride; ar.fmt = (u8)(va >> 1 & 7); ar.comps = (va & 1) ? 3 : 2;
                
                // most of them are the same as in the frame before: then its copy serves again, which also tells the interpolation that nothing moved
                auto& last = snaps_[{arr_[k].addr, (u32)need}]; const u8* now = mem_->host(GuestMem::canon(arr_[k].addr)); last.frame = sum_frame_;
                if (!last.data || memcmp(last.data->data(), now, need) != 0) last.data = std::make_shared<std::vector<u8>>(now, now + need);
                ar.data = last.data; arrs_.push_back(ar); }
            emit_aurora(0x0010 + k); w64((u64)(uintptr_t)host_ptr(arr_[k].addr, 4)); w32((u32)need); w8(0);
        }
    }
}

// ---- save states ----
void GxFifo::dump(BinW& w) const {
    w.u32(0x47583031);
    for (int i = 0; i < 256; i++) w.u32(cp_[i]);
    for (int i = 0; i < 256; i++) w.u32(bps_[i]);
    w.u32((u32)xf_.size()); for (u32 v : xf_) w.u32(v);
    w.u32((u32)hw_.size()); for (auto& kv : hw_) { w.u32(kv.first); w.u32(kv.second); }
}

void GxFifo::reset() {
    drop_pending(); out_.clear(); recs_.clear(); arrs_.clear(); draws_.clear(); hw_.clear(); frame_done_ = display_keep_ = split_ = split_frame_ = false; sum_frame_++;
    seg_start_ = 0; seg_cand_ = best_off_ = best_lo_ = best_hi_ = -1; seg_persp_ = best_persp_ = 0; texdirty_ = tlut_dirty_ = 0xffffffffu; bpmask_ = 0xffffff;
    for (auto& a : arr_) a = Arr{};
}

void GxFifo::resync() {
    for (auto& l : layouts_) l = Layout{};
    std::array<u32, 256> cp = cp_; u32 bp[256]; for (int i = 0; i < 256; i++) bp[i] = bps_[i] & 0xffffff; std::vector<u32> xf(xf_.begin(), xf_.end());
    drop_pending(); texdirty_ = 0xffffffffu; tlut_dirty_ = 0xffffffffu;
    BinW s;
    auto be32 = [&](u32 v) { s.u8(v >> 24); s.u8(v >> 16); s.u8(v >> 8); s.u8(v); };
    for (int rg = 0; rg < 256; rg++) if (cp[rg]) { s.u8(0x08); s.u8(rg); be32(cp[rg]); }
    for (u32 a = 0; a < xf.size();) { u32 cnt = std::min<u32>(16, (u32)xf.size() - a); bool any = false; for (u32 k = 0; k < cnt; k++) any |= xf[a + k] != 0; if (any) { s.u8(0x10); be32((cnt - 1) << 16 | a); for (u32 k = 0; k < cnt; k++) be32(xf[a + k]); } a += cnt; }
    static const u8 skip[] = {0x45, 0x46, 0x47, 0x48, 0x52, 0x66, 0x67};
    for (int rg = 0; rg < 256; rg++) { if (!bp[rg] || rg == 0xFE) continue; bool sk = false; for (u8 x : skip) sk |= x == rg; if (!sk) { s.u8(0x61); be32((u32)rg << 24 | bp[rg]); } }
    u32 keep[7]; static const int skr[] = {0x45, 0x46, 0x47, 0x48, 0x52, 0x66, 0x67}; for (int i = 0; i < 7; i++) keep[i] = bpv_[skr[i]];
    parse(s.b.data(), s.b.size(), mem_, 0);
    for (int i = 0; i < 7; i++) bpv_[skr[i]] = keep[i];
}

bool GxFifo::load(BinR& r) {
    if (r.u32() != 0x47583031) return false;
    std::array<u32, 256> cp; u32 bp[256]; for (int i = 0; i < 256; i++) cp[i] = r.u32(); for (int i = 0; i < 256; i++) bp[i] = r.u32();
    u32 nx = r.u32(); std::vector<u32> xf(nx); for (u32 i = 0; i < nx; i++) xf[i] = r.u32();
    hw_.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) { u32 a = r.u32(); hw_[a] = r.u32(); }
    if (!r.ok) return false;
    drop_pending(); out_.clear(); frame_done_ = false; sum_frame_++; texdirty_ = 0xffffffffu; tlut_dirty_ = 0xffffffffu;
    for (auto& a : arr_) { a.addr = 0; a.emitted = 0; }
    // push the register state to the renderer through the normal parser (which also rebuilds our own shadows and dirty flags)
    BinW s;
    auto be32 = [&](u32 v) { s.u8(v >> 24); s.u8(v >> 16); s.u8(v >> 8); s.u8(v); };
    for (int rg = 0; rg < 256; rg++) if (cp[rg]) { s.u8(0x08); s.u8(rg); be32(cp[rg]); }
    for (u32 a = 0; a < nx;) {   // XF memory in chunks of up to 16 words (skip all-zero chunks)
        u32 cnt = std::min<u32>(16, nx - a); bool any = false; for (u32 k = 0; k < cnt; k++) any |= xf[a + k] != 0;
        if (any) { s.u8(0x10); be32((cnt - 1) << 16 | a); for (u32 k = 0; k < cnt; k++) be32(xf[a + k]); }
        a += cnt;
    }
    static const u8 skip[] = {0x45, 0x46, 0x47, 0x48, 0x52, 0x66, 0x67};   // BP registers that trigger actions (finish, token, copies, cache invalidates)
    for (int rg = 0; rg < 256; rg++) { if (!bp[rg] || rg == 0xFE) continue; bool sk = false; for (u8 x : skip) sk |= x == rg; if (!sk) { s.u8(0x61); be32((u32)rg << 24 | (bp[rg] & 0xffffff)); } }
    parse(s.b.data(), s.b.size(), mem_, 0);
    for (int rg : {0x45, 0x46, 0x47, 0x48, 0x52, 0x66, 0x67}) { bpv_[rg] = (u32)rg << 24 | (bp[rg] & 0xffffff); bps_[rg] = bp[rg] & 0xffffff; }
    return true;
}

// ---- widescreen (--aspect 16:9): the game still thinks in 640x480. We widen what reaches the renderer: viewport x/width, scissor and EFB copy x/width (by k = wide_w/640),
// perspective projections get a smaller x scale (same vertical FOV, more horizontal view: Hor+) and orthographic ones (HUD, menus) are squeezed to stay a centred 4:3 block.
// The game's own frustum culling still uses the 4:3 FOV, so objects at the far left/right edges can pop in.
static inline u32 f2u(float f) { u32 u; memcpy(&u, &f, 4); return u; }
static inline float u2f(u32 u) { float f; memcpy(&f, &u, 4); return f; }
bool GxFifo::patch_wide_xf(u32 addr, std::vector<u32>& w) {
    float k = (float)wide_w / 640.f; bool changed = false;
    auto at = [&](u32 reg) -> u32* { return (reg >= addr && reg < addr + w.size()) ? &w[reg - addr] : nullptr; };
    // viewport: 0x101A wd (half width), 0x101B -ht, 0x101C zrange, 0x101D xorig (centre + 342), 0x101E yorig, 0x101F zorig
    if (u32* wd = at(0x101A)) { float hw = u2f(*wd); if (hw > 0) { float ncx; u32* xo = at(0x101D); float cx = xo ? u2f(*xo) - 342.f : 0; float left = cx - hw; (void)ncx; *wd = f2u(hw * k); if (xo) *xo = f2u(left * k + hw * k + 342.f); changed = true; } }
    else if (u32* xo = at(0x101D)) { /* the centre alone changed: needs the width, which we do not have here */ (void)xo; }
    // projection: 0x1020 p00, 0x1021 p02/p03, 0x1022 p11, 0x1023 p12/p13, 0x1024 p22, 0x1025 p23, 0x1026 type (0 perspective, 1 orthographic)
    if (addr <= 0x1026 && addr + w.size() > 0x1026) {
        // a perspective projection the game already built wide (its camera aspect set to the window's, main_aurora.cpp: widened culling too) is left as it
        // is; one still at 4:3 (p11 / p00 ~ 4/3: a camera the aspect poke does not reach) gets the Hor+ x scale; orthographic (HUD, menus) is always squeezed
        u32* tp = at(0x1026); const bool persp = tp && *tp == 0; u32* p00 = at(0x1020); u32* p11 = at(0x1022);
        const bool already_wide = persp && p00 && p11 && u2f(*p00) != 0.f && std::fabs(u2f(*p11) / u2f(*p00) - (float)wide_w / 480.f) < 0.02f;
        if (!already_wide) {
            if (p00) { *p00 = f2u(u2f(*p00) / k); changed = true; }
            if (u32* p0x = at(0x1021)) { *p0x = f2u(u2f(*p0x) / k); changed = true; }
        }
    }
    return changed;
}
u32 GxFifo::patch_wide_bp(u32 r, u32 v) {
    float k = (float)wide_w / 640.f; u32 d = v & 0xffffff;
    if (r == 0x20 || r == 0x21) { u32 x = d >> 12 & 0x7ff, y = d & 0xfff; x = (u32)((float)(x - 342) * k + 342.5f); if (r == 0x21) x += (u32)(k - 1.f + 0.5f); return (u32)r << 24 | (x & 0x7ff) << 12 | (y & 0xfff); }
    if (r == 0x49) { u32 x = d & 0x3ff, y = d >> 10 & 0x3ff; if (x == 0) return v; x = (u32)(x * k); return (u32)r << 24 | (y & 0x3ff) << 10 | (x & 0x3ff); }
    if (r == 0x4A) { u32 wd = (d & 0x3ff) + 1, ht = d >> 10 & 0x3ff; if (wd != 640) return v; wd = (u32)wide_w; return (u32)r << 24 | (ht & 0x3ff) << 10 | ((wd - 1) & 0x3ff); }
    return v;
}

static inline unsigned f2u_i(float f) { unsigned u; memcpy(&u, &f, 4); return u; }
void GxFifo::set_proj_unsqueezed(bool on) {
    if (on == proj_unsqueezed_) return;
    proj_unsqueezed_ = on;
    std::vector<u32> w(xf_.begin() + 0x1020, xf_.begin() + 0x1027);   // the game's own (4:3) words
    if (!on) patch_wide_xf(0x1020, w);
    std::vector<u8> nb = {0x10, 0, 6, 0x10, 0x20}; for (u32 v : w) { nb.push_back(v >> 24); nb.push_back(v >> 16); nb.push_back(v >> 8); nb.push_back(v); }
    emit(nb.data(), nb.size());
}

// texture 0 is at most 16x16 texels: a flat colour (dim / fade overlays are drawn with such textures)
bool GxFifo::tiny_tex0() const { u32 v = bpv_[0x88] & 0xffffff; if (!v) return false; return (v & 0x3ff) < 16 && (v >> 10 & 0x3ff) < 16; }

// an untextured ortho draw whose vertices span x = 0..640 (direct F32 positions): a full-screen fade / band
bool GxFifo::full_width_quad(const u8* v, int count, int vat, int vs) const {
    u32 lo = cp_reg(0x50), a = cp_reg(0x70 + vat); int pm = lo >> 9 & 3;
    int off = (lo & 1); for (int i = 0; i < 8; i++) if (lo >> (1 + i) & 1) off++;
    float mn = 1e30f, mx = -1e30f;
    for (int k = 0; k < count && k < 64; k++) {
        const u8* q = v + (size_t)k * vs + off; u32 b;
        if (pm == 1 && ((a >> 1) & 7) == 4) b = (u32)q[0] << 24 | q[1] << 16 | q[2] << 8 | q[3];
        else if ((pm == 2 || pm == 3) && ((a >> 1) & 7) == 4 && mem_) {
            u32 ix = pm == 2 ? q[0] : (u32)q[0] << 8 | q[1], ad = arr_[0].addr + ix * (cp_reg(0xB0) & 0xff);
            if (!mem_->is_ram(ad)) return false; b = mem_->rd32(ad);
        } else return false;
        float f; memcpy(&f, &b, 4); mn = std::min(mn, f); mx = std::max(mx, f);
    }
    if (mx - mn < 8.f) {   // unit quad scaled by the position matrix (row 0: x' = a*x + d)
        u32 ua = xf_[0], ud = xf_[3]; float ma, md; memcpy(&ma, &ua, 4); memcpy(&md, &ud, 4);
        float t0 = mn * ma + md, t1 = mx * ma + md; mn = std::min(t0, t1); mx = std::max(t0, t1);
    }
    return (mn <= 0.5f && mx >= 639.5f) || (mn <= -0.99f && mx >= 0.99f && mx - mn < 2.5f);   // pixel space, or a clip-space unit quad
}
