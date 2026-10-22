// interp.h - 60 fps frame interpolation, step 1: CAMERA ONLY (enhanced option, 2026-10-12; game logic stays at 30 Hz).
// GX has no separate camera matrix: every object's modelview (XF position matrix) is view x model, computed by the game. For anything that does not
// move between two game frames, Mprev x Mcur^-1 = Vprev x Vcur^-1 = the camera delta D, whatever the object. So the delta is estimated by a vote over
// all position-matrix loads of the main 3D segment matched across the two frames (key = XF address + order of that address in the frame): the
// largest group of matching deltas is the camera (the static world). The in-between picture is the CURRENT frame's command list with every
// perspective position matrix M replaced by Dh x M and every normal matrix N by Rh x N, where Dh is half of D (half the rotation, half the
// translation): the camera halfway between the two ticks, objects where they are now (step 2 interpolates objects). Shown one retrace before the real
// frame. No interpolation (the real frame is shown twice) when: no clear camera majority (cuts), a big jump (teleports, > kMaxDeg / kMaxMove), the
// EFB-keep path (loading screens), state loads, the pause menu, movies (no game frames).
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <set>
#include <vector>

namespace interp {
struct MtxRec { uint32_t off = 0, len = 0, dl = 0, group = 0; uint16_t xa = 0; uint8_t kind = 0, n = 0; float v[16] = {}; bool persp = false, main = false; uint64_t sig = 0; uint32_t verts = 0; };   // verts: vertices drawn with this load (until the next load into its slot)   // sig: signature of the draw the load belongs to   // kind 0 = position (3x4), 1 = normal (3x3), 2 = texture (2x4 / 3x4, XF 0x78-0xFF, post 0x500-0x5FF), 3 = light object words (XF 0x600-0x67F, view space)
// step 3: a vertex position array the frame points Aurora at (CPU-skinned characters, particles), snapshotted when the frame was translated
struct ArrRec { uint32_t off = 0, addr = 0, size = 0, stride = 0, group = 0; uint8_t fmt = 0, comps = 0; bool main = false; std::shared_ptr<std::vector<uint8_t>> data; };
struct Affine { float m[12]; };   // 3x4 row-major: x' = m0 x + m1 y + m2 z + m3, ...
constexpr float kMaxDeg = 25.f, kMaxMove = 12.f;   // larger camera changes in one tick are cuts / teleports

inline Affine mul(const Affine& a, const Affine& b) { Affine r;
    for (int i = 0; i < 3; i++) { for (int j = 0; j < 3; j++) r.m[i * 4 + j] = a.m[i * 4] * b.m[j] + a.m[i * 4 + 1] * b.m[4 + j] + a.m[i * 4 + 2] * b.m[8 + j];
        r.m[i * 4 + 3] = a.m[i * 4] * b.m[3] + a.m[i * 4 + 1] * b.m[7] + a.m[i * 4 + 2] * b.m[11] + a.m[i * 4 + 3]; }
    return r; }
inline bool inverse(const Affine& a, Affine& r) {   // general 3x3 inverse (model matrices may scale) + translation
    const float* m = a.m; float c00 = m[5] * m[10] - m[6] * m[9], c01 = m[6] * m[8] - m[4] * m[10], c02 = m[4] * m[9] - m[5] * m[8];
    float det = m[0] * c00 + m[1] * c01 + m[2] * c02; if (std::fabs(det) < 1e-12f) return false; float id = 1.f / det;
    float i3[9] = {c00 * id, (m[2] * m[9] - m[1] * m[10]) * id, (m[1] * m[6] - m[2] * m[5]) * id,
                   c01 * id, (m[0] * m[10] - m[2] * m[8]) * id, (m[2] * m[4] - m[0] * m[6]) * id,
                   c02 * id, (m[1] * m[8] - m[0] * m[9]) * id, (m[0] * m[5] - m[1] * m[4]) * id};
    for (int i = 0; i < 3; i++) { for (int j = 0; j < 3; j++) r.m[i * 4 + j] = i3[i * 3 + j]; r.m[i * 4 + 3] = -(i3[i * 3] * m[3] + i3[i * 3 + 1] * m[7] + i3[i * 3 + 2] * m[11]); }
    return true; }
inline void to_quat(const float* R, int stride, float q[4]) {   // rotation part (row stride 4 for Affine) -> quaternion w x y z
    float r00 = R[0], r01 = R[1], r02 = R[2], r10 = R[stride], r11 = R[stride + 1], r12 = R[stride + 2], r20 = R[2 * stride], r21 = R[2 * stride + 1], r22 = R[2 * stride + 2];
    float t = r00 + r11 + r22;
    if (t > 0) { float s = std::sqrt(t + 1.f) * 2; q[0] = 0.25f * s; q[1] = (r21 - r12) / s; q[2] = (r02 - r20) / s; q[3] = (r10 - r01) / s; }
    else if (r00 > r11 && r00 > r22) { float s = std::sqrt(1.f + r00 - r11 - r22) * 2; q[0] = (r21 - r12) / s; q[1] = 0.25f * s; q[2] = (r01 + r10) / s; q[3] = (r02 + r20) / s; }
    else if (r11 > r22) { float s = std::sqrt(1.f + r11 - r00 - r22) * 2; q[0] = (r02 - r20) / s; q[1] = (r01 + r10) / s; q[2] = 0.25f * s; q[3] = (r12 + r21) / s; }
    else { float s = std::sqrt(1.f + r22 - r00 - r11) * 2; q[0] = (r10 - r01) / s; q[1] = (r02 + r20) / s; q[2] = (r12 + r21) / s; q[3] = 0.25f * s; }
    float n = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]); for (int i = 0; i < 4; i++) q[i] /= n; }
inline void from_quat(const float q[4], float* R, int stride) {
    float w = q[0], x = q[1], y = q[2], z = q[3];
    R[0] = 1 - 2 * (y * y + z * z); R[1] = 2 * (x * y - z * w); R[2] = 2 * (x * z + y * w);
    R[stride] = 2 * (x * y + z * w); R[stride + 1] = 1 - 2 * (x * x + z * z); R[stride + 2] = 2 * (y * z - x * w);
    R[2 * stride] = 2 * (x * z - y * w); R[2 * stride + 1] = 2 * (y * z + x * w); R[2 * stride + 2] = 1 - 2 * (x * x + y * y); }
inline float angle_deg(const Affine& d) { float t = (d.m[0] + d.m[5] + d.m[10] - 1.f) * 0.5f; t = std::fmax(-1.f, std::fmin(1.f, t)); return std::acos(t) * 57.29578f; }
inline float move(const Affine& d) { return std::sqrt(d.m[3] * d.m[3] + d.m[7] * d.m[7] + d.m[11] * d.m[11]); }
inline bool close(const Affine& a, const Affine& b) {
    float dr = 0, dt = 0; for (int i = 0; i < 3; i++) { for (int j = 0; j < 3; j++) dr = std::fmax(dr, std::fabs(a.m[i * 4 + j] - b.m[i * 4 + j])); dt = std::fmax(dt, std::fabs(a.m[i * 4 + 3] - b.m[i * 4 + 3])); }
    return dr < 2e-3f && dt < 2e-3f * (1.f + move(a)) + 2e-3f; }
inline bool rigid(const Affine& d) {   // a camera delta is a rotation + translation (no scale, no shear)
    for (int i = 0; i < 3; i++) { float n = d.m[i * 4] * d.m[i * 4] + d.m[i * 4 + 1] * d.m[i * 4 + 1] + d.m[i * 4 + 2] * d.m[i * 4 + 2]; if (std::fabs(n - 1.f) > 2e-3f) return false; }
    return true; }

// a matrix load's identity across ticks: the display list it came from (0 = the main stream), its XF address (matrix slot) and its order among the
// loads with that list + slot in the main segment
struct Key { uint32_t dl; uint16_t xa; int ord; bool operator<(const Key& o) const { return dl != o.dl ? dl < o.dl : xa != o.xa ? xa < o.xa : ord < o.ord; } };
struct Keyer { std::map<std::pair<uint32_t, uint16_t>, int> ord; Key next(const MtxRec& r) { return {r.dl, r.xa, ord[{r.dl, r.xa}]++}; } };
inline bool counted(const MtxRec& r) { return r.kind == 0 && r.main && r.persp; }
inline std::map<Key, Affine> keyed(const std::vector<MtxRec>& recs) {
    std::map<Key, Affine> k; Keyer ky;
    for (const auto& r : recs) if (counted(r)) { Affine a; memcpy(a.m, r.v, sizeof a.m); k[ky.next(r)] = a; }
    return k; }
// the view matrix of a frame: the level geometry is drawn with an identity model matrix, so many loads carry exactly the view matrix (61 of the
// 6458 at ST1D1 f3401); the most common exact matrix with >= 8 loads. Busy scenes (swimming in spray by the waterfall) defeat the vote below.
struct View { bool ok = false; Affine m{}; int count = 0; };
// 2026-10-12 night: weighted by VERTICES drawn (MtxRec::verts), not loads: the level geometry is drawn with the view itself and carries most vertices
// (the waterfall ripples won by load count, not by vertices). ok = that matrix draws >= 25 % of the frame's perspective vertices.
inline View view_of(const std::vector<MtxRec>& recs) {
    std::map<std::vector<uint32_t>, long> cnt; long total = 0; for (const auto& r : recs) if (counted(r)) { std::vector<uint32_t> k(12); memcpy(k.data(), r.v, 48); cnt[k] += r.verts; total += r.verts; }
    View v; long bw = 0; const std::vector<uint32_t>* best = nullptr; for (const auto& kv : cnt) if (kv.second > bw) { bw = kv.second; best = &kv.first; }
    v.count = (int)std::min<long>(bw, 1 << 30);
    if (best && bw >= 500 && bw * 4 >= total) { memcpy(v.m.m, best->data(), 48); v.ok = rigid(v.m); } return v; }
inline Affine halfway(const Affine& d) {   // half of a rigid delta: slerp(identity, R, 0.5) + half the translation
    Affine h; float q[4]; to_quat(d.m, 4, q); if (q[0] < 0) for (float& c : q) c = -c;
    float g[4] = {q[0] + 1.f, q[1], q[2], q[3]}; float n = std::sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2] + g[3] * g[3]); for (float& c : g) c /= n;
    from_quat(g, h.m, 4); h.m[3] = d.m[3] * 0.5f; h.m[7] = d.m[7] * 0.5f; h.m[11] = d.m[11] * 0.5f; return h; }
constexpr float kObjMaxMove = 4.f;
inline float obj_max_deg() { static const float v = getenv("TAK2_INTERP_MAXDEG") ? (float)atof(getenv("TAK2_INTERP_MAXDEG")) : 45.f; return v; }   // per-tick rotation limit for an object's own motion   // an object moving more than this in one tick (relative to the camera) is a teleport / pop: no interpolation of it

struct Estimate { bool ok = false; Affine half{}, full{}, second_d{}; int votes = 0, matched = 0, second = 0; float deg = 0, dist = 0; const char* why = ""; };
// the camera delta between two frames (prev -> cur) by vote; `half` = the transform for the picture halfway between them
inline Estimate estimate(const std::map<Key, Affine>& prev, const std::map<Key, Affine>& cur, const View* vprev = nullptr, const View* vcur = nullptr, const Affine* hint = nullptr) {
    Estimate e;
    if (vprev && vcur && vprev->ok && vcur->ok && getenv("TAK2_INTERP_VIEWMODE")) {   // test only: the camera from the frames' most common matrix (wrong by the waterfall: 84 rotating ripple loads beat the view)
        Affine inv; if (inverse(vcur->m, inv)) { Affine d = mul(vprev->m, inv);
            if (rigid(d)) { e.full = d; e.deg = angle_deg(d); e.dist = move(d); e.votes = vcur->count; e.matched = (int)cur.size();
                if (e.deg > kMaxDeg || e.dist > kMaxMove) { e.why = "camera jump (cut / teleport)"; return e; }
                e.half = halfway(d); e.ok = true; return e; } } } std::vector<Affine> ds;
    for (const auto& kv : cur) { auto it = prev.find(kv.first); if (it == prev.end()) continue; Affine inv; if (!inverse(kv.second, inv)) continue; Affine d = mul(it->second, inv); if (rigid(d)) ds.push_back(d); }
    e.matched = (int)ds.size(); if (ds.size() < 4) { e.why = "too few matched matrices"; return e; }
    size_t step = ds.size() > 96 ? ds.size() / 96 : 1; int best = -1; size_t bi = 0; std::vector<std::pair<int, size_t>> cand;
    for (size_t i = 0; i < ds.size(); i += step) { int c = 0; for (const auto& d : ds) c += close(ds[i], d); cand.push_back({c, i}); if (c > best) { best = c; bi = i; } }
    int second = 0; for (auto& c : cand) if (!close(ds[c.second], ds[bi]) && c.first > second) { second = c.first; e.second_d = ds[c.second]; }
    e.second = second;   // the largest group that is a different motion
    e.votes = best;
    // the camera = the static world: a clear winner (>= 24 matrices, >= 15 % of the matched ones, >= 1.5x any other common motion unless the camera is still). Busy scenes (Dream
    // Fortress: effects and animated objects) have the static world at ~23 %, so a plain majority rule rejected them; a cut leaves no clear winner.
    const bool still = angle_deg(ds[bi]) < 1e-3f && move(ds[bi]) < 1e-4f; bool still_hint_ok = false;   // the camera did not move: a group of objects moving together (Tak and what he carries, a platform) is not a cut
    if (!still && best * 2 < second * 3 && hint && second >= 24) {   // two similar groups (the camera's static world vs a group moving together, e.g. rotating water
        // ripples by the waterfall): the camera moves smoothly, so take the one nearer the previous tick's camera delta
        auto dist_to = [&](const Affine& d) { return std::fabs(angle_deg(mul(d, [&] { Affine hi; return inverse(*hint, hi) ? hi : *hint; }()))) + 10.f * std::fabs(move(d) - move(*hint)); };
        const float db = dist_to(ds[bi]), d2 = dist_to(e.second_d);
        if (d2 < db) { std::swap(best, second); for (size_t i = 0; i < ds.size(); i++) if (close(ds[i], e.second_d)) { bi = i; break; } }
        if (std::min(db, d2) < 1.5f) { e.votes = best; still_hint_ok = true; }
    }
    if (best < 24 || best * 100 < (int)ds.size() * 10 || (!still && !still_hint_ok && best * 2 < second * 3)) { e.why = "no clear camera motion (cut)"; return e; }
    const Affine& d = ds[bi]; e.full = d; e.deg = angle_deg(d); e.dist = move(d);
    if (e.deg > kMaxDeg || e.dist > kMaxMove) { e.why = "camera jump (cut / teleport)"; return e; }
    e.half = halfway(d);
    e.ok = true; return e; }

inline void put_be32(std::vector<uint8_t>& o, uint32_t v) { o.push_back(v >> 24); o.push_back(v >> 16); o.push_back(v >> 8); o.push_back(v); }
// the in-between command list: `buf` with every main-segment perspective matrix load re-emitted as an immediate XF write of Dh x M (normals: Rh x N).
// *look_off is moved by the size changes before it.
// step 2 (objects, `prev` given): each matched position matrix gets half of ITS OWN delta Mprev x Mcur^-1 (camera and object motion together; for
// the static world that is the camera delta); unmatched, non-rigid (scaling) or too-far deltas fall back to the camera's half delta. A normal matrix
// takes the rotation of the position matrix last loaded into the same slot (pos XF address / 4 == (normal XF address - 0x400) / 3).
struct BuildStats { int objects = 0, camera = 0, unmatched = 0, nonrigid = 0, toofar = 0, tex_blend = 0, tex_same = 0, tex_held = 0; };
// texture matrices (scrolling water, animated UVs). The game loads them from the CPU stream into the same slot for many draws, and the number of loads
// changes from tick to tick, so a plain (dl, slot, order) key pairs different draws (seen 2026-10-12: 0.00 -> 0.15). Key = the position matrix load the
// texture load follows (its draw: that load's own key), the slot, the order among the texture loads after that position load, and how many there are:
// when that number differs between ticks the keys do not match and the draw is held as in the next real frame.
struct TKey { Key a; uint16_t xa; int k, total; bool operator<(const TKey& o) const {
    if (a < o.a || o.a < a) return a < o.a; if (xa != o.xa) return xa < o.xa; if (k != o.k) return k < o.k; return total < o.total; } };
inline std::vector<TKey> tex_keys(const std::vector<MtxRec>& recs) {
    std::vector<TKey> out(recs.size()); std::vector<int> anchor_of(recs.size(), -1); std::vector<Key> akey; Keyer ky; int cur = -1;
    std::vector<std::map<uint16_t, int>> cnt;
    for (size_t i = 0; i < recs.size(); i++) { const auto& r = recs[i];
        if (counted(r)) { akey.push_back(ky.next(r)); cnt.emplace_back(); cur = (int)akey.size() - 1; continue; }
        if (r.kind != 2 || !r.main) continue;
        if (cur < 0) { akey.push_back(Key{0xffffffffu, 0xffff, -1}); cnt.emplace_back(); cur = (int)akey.size() - 1; }
        anchor_of[i] = cur; out[i].a = akey[cur]; out[i].xa = r.xa; out[i].k = cnt[cur][r.xa]++; }
    for (size_t i = 0; i < recs.size(); i++) if (anchor_of[i] >= 0) out[i].total = cnt[anchor_of[i]][recs[i].xa];
    return out; }
// the previous tick's matrices by (draw signature, XF slot): a matrix is paired with the NEAREST one of draws that draw the same thing (same display list /
// arrays / texture / count), so neither a changing number of loads nor two instances of one plant model swap partners between ticks
struct SigPrev { std::map<std::pair<uint64_t, uint16_t>, std::vector<Affine>> pos; std::map<std::pair<uint64_t, uint16_t>, std::vector<std::vector<float>>> tex; };
inline SigPrev sig_prev(const std::vector<MtxRec>& recs) { SigPrev sp;
    for (const auto& r : recs) { if (!r.main || !r.sig) continue;
        if (counted(r)) { Affine m; memcpy(m.m, r.v, sizeof m.m); sp.pos[{r.sig, r.xa}].push_back(m); }
        else if (r.kind == 2) sp.tex[{r.sig, r.xa}].push_back(std::vector<float>(r.v, r.v + r.n)); }
    return sp; }
inline float tex_dist(const std::vector<float>& p, const float* c, int n) {   // texture offsets modulo 1
    if ((int)p.size() != n) return 1e30f; float d = 0; for (int i = 0; i < n; i++) { float e = c[i] - p[i]; if (i == 3 || i == 7) e -= std::nearbyint(e); d += std::fabs(e); } return d; }
inline std::map<TKey, std::vector<float>> tkeyed(const std::vector<MtxRec>& recs) { std::map<TKey, std::vector<float>> k; auto keys = tex_keys(recs);
    for (size_t i = 0; i < recs.size(); i++) if (recs[i].kind == 2 && recs[i].main) k[keys[i]] = std::vector<float>(recs[i].v, recs[i].v + recs[i].n); return k; }
// halfway between the previous tick's texture matrix p and this tick's c, written to out; false = cannot be blended (draw it as in the next real frame).
// A scrolling offset wraps (the game keeps it in 0..1, or resets it by a whole repeat): the translation difference is taken modulo 1 (a whole repeat
// shows the same texture with repeat wrapping), and an offset that jumps by more than a tenth of a repeat even modulo 1 is a reset, not a scroll
// (the water at Wetstone Lake scrolls 0.0003-0.017 per tick).
// Projective 3x4 matrices (third row not 0 0 0 1: projected / environment textures, whose translation is not a texture offset) are lerped without wrap.
inline bool tex_half(const std::vector<float>& p, const float* c, int n, float* out) {
    if ((int)p.size() != n) return false;
    const bool affine2d = n == 8 || (std::fabs(c[8]) < 1e-6f && std::fabs(c[9]) < 1e-6f && std::fabs(c[10]) < 1e-6f && std::fabs(c[11] - 1.f) < 1e-6f &&
                                     std::fabs(p[8]) < 1e-6f && std::fabs(p[9]) < 1e-6f && std::fabs(p[10]) < 1e-6f && std::fabs(p[11] - 1.f) < 1e-6f);
    for (int i = 0; i < n; i++) {
        if (!std::isfinite(p[i]) || !std::isfinite(c[i])) return false;
        float d = c[i] - p[i];
        if (affine2d && (i == 3 || i == 7)) { d -= std::nearbyint(d); if (std::fabs(d) > 0.1f) return false; }
        else if (std::fabs(d) > 0.1f * std::fmax(1.f, std::fmax(std::fabs(c[i]), std::fabs(p[i])))) return false;   // a jump (new animation frame / reset), not a smooth change
        out[i] = c[i] - 0.5f * d; }
    return true; }
inline std::vector<uint8_t> build(const std::vector<uint8_t>& buf, const std::vector<MtxRec>& recs, const Affine& half, long* look_off, const std::map<Key, Affine>* prev = nullptr, BuildStats* st = nullptr, const std::set<uint32_t>* frozen = nullptr, const SigPrev* sp = nullptr, bool tex_on = false, std::vector<std::pair<uint32_t, long>>* edits = nullptr) {
    std::vector<uint8_t> o; o.reserve(buf.size() + recs.size() * 48); size_t at = 0; long shift = 0; const long lo = look_off ? *look_off : -1;
    // pass 1: which position matrices can follow their own motion; a draw's matrices (same `group`: loaded before the same draw, e.g. one body part's
    // bones) are all-or-nothing, so a skeleton is never half interpolated (Tak's attack spin: a few bones over the limit gave a broken in-between pose)
    std::map<uint32_t, bool> group_bad; std::vector<int> own_ok(recs.size(), 0);
    std::vector<const Affine*> pmatch(recs.size(), nullptr);   // the previous tick's matrix of the same thing
    if (prev) { static const bool keymatch = getenv("TAK2_INTERP_KEYMATCH") != nullptr; const Affine camf = mul(half, half); Keyer k0;
        for (size_t i = 0; i < recs.size(); i++) { const auto& r = recs[i]; if (!counted(r)) continue; Key key = k0.next(r); if (!r.main || !r.persp) continue;
            if (keymatch || !sp) { auto it = prev->find(key); if (it != prev->end()) pmatch[i] = &it->second; continue; }
            auto it = sp->pos.find({r.sig, r.xa}); if (!r.sig || it == sp->pos.end()) continue;
            Affine m; memcpy(m.m, r.v, sizeof m.m); const Affine pred = mul(camf, m); float bd = 1e30f, bd2 = 1e30f; const Affine* best = nullptr;
            for (const auto& c : it->second) { float dt = std::sqrt((c.m[3] - pred.m[3]) * (c.m[3] - pred.m[3]) + (c.m[7] - pred.m[7]) * (c.m[7] - pred.m[7]) + (c.m[11] - pred.m[11]) * (c.m[11] - pred.m[11])), dr = 0;
                for (int q : {0, 1, 2, 4, 5, 6, 8, 9, 10}) dr += std::fabs(c.m[q] - pred.m[q]);
                const float d = dt + 2.f * dr;
                if (best && d == bd && memcmp(c.m, best->m, sizeof c.m) == 0) continue;   // an identical matrix (the same thing drawn twice) is no rival
                if (d < bd) { bd2 = bd; bd = d; best = &c; } else if (d < bd2) bd2 = d; }
            // only a CLEAR partner: many particles / sprites share one signature, and a spawning or dense cloud would otherwise pair a sprite with a
            // neighbour (an in-between at the midpoint of two unrelated sprites = a picture of its own = A-B-A). Ambiguous = unmatched: the current
            // position with the camera's half step, consistent with the next real frame.
            // and a SMALL residual: an object that despawns and respawns elsewhere (a looping village object, every 5 s in PLNTRM1B) has a single
            // candidate and was drawn halfway between its two places (16-19 % smear pictures); real motion is far below this (Tak runs ~0.15 / tick)
            static const float match_max = getenv("TAK2_INTERP_MATCHMAX") ? (float)atof(getenv("TAK2_INTERP_MATCHMAX")) : 1.5f;
            if (best && bd < match_max && (bd2 >= 1e29f || bd2 > 2.f * bd + 0.02f)) pmatch[i] = best; } }
    if (prev) { Keyer k1; for (size_t i = 0; i < recs.size(); i++) { const auto& r = recs[i]; if (!counted(r)) continue; Key key = k1.next(r);
        if (!r.main || !r.persp) continue; (void)key; Affine m; memcpy(m.m, r.v, sizeof m.m); Affine inv; bool ok = false;
        if (pmatch[i] && inverse(m, inv)) { const Affine& mp = *pmatch[i]; Affine d = mul(mp, inv); Affine cam = mul(half, half), ci;
            float ox = mp.m[3] - (cam.m[0] * m.m[3] + cam.m[1] * m.m[7] + cam.m[2] * m.m[11] + cam.m[3]), oy = mp.m[7] - (cam.m[4] * m.m[3] + cam.m[5] * m.m[7] + cam.m[6] * m.m[11] + cam.m[7]),
                  oz = mp.m[11] - (cam.m[8] * m.m[3] + cam.m[9] * m.m[7] + cam.m[10] * m.m[11] + cam.m[11]);
            const float omove = std::sqrt(ox * ox + oy * oy + oz * oz); const float orot = inverse(cam, ci) ? angle_deg(mul(d, ci)) : angle_deg(d);
            ok = omove <= kObjMaxMove && orot <= obj_max_deg() && (rigid(d) || orot <= 20.f); }
        own_ok[i] = ok ? 1 : 0; if (!ok) group_bad[r.group] = true; } }
    // texture matrices: a draw's texture matrices are blended together or not at all (two scrolling layers of one water surface stay in step)
    std::map<uint32_t, bool> tgroup_bad; std::vector<std::array<float, 12>> tout(recs.size()); std::vector<int> tstate(recs.size(), 0);   // 1 blended, 2 unchanged, 0 held
    const bool tprev = sp && tex_on;
    if (tprev) { for (size_t i = 0; i < recs.size(); i++) { const auto& r = recs[i]; if (r.kind != 2 || !r.main) continue;
        auto cs = r.sig ? sp->tex.find({r.sig, r.xa}) : sp->tex.end(); const std::vector<float>* bestp = nullptr; float bd = 1e30f;
        if (cs != sp->tex.end()) for (const auto& c : cs->second) { float d = tex_dist(c, r.v, r.n); if (d < bd) { bd = d; bestp = &c; } }
        bool ok = bestp && tex_half(*bestp, r.v, r.n, tout[i].data());
        { static const bool dbg = getenv("TAK2_TEXWHY") != nullptr; static int shown = 0; if (dbg && !ok && shown < 400) { shown++;   // why a texture matrix is held
            if (!bestp) fprintf(stderr, "[texwhy] no draw with this signature last tick: group %u xa %02X sig %016llX t %.4f %.4f\n", r.group, r.xa, (unsigned long long)r.sig, r.v[3], r.v[7]);
            else fprintf(stderr, "[texwhy] jump: group %u xa %02X n %d prev t %.4f %.4f m %.4f %.4f %.4f %.4f -> t %.4f %.4f m %.4f %.4f %.4f %.4f\n", r.group, r.xa, r.n, (*bestp)[3], (*bestp)[7], (*bestp)[0], (*bestp)[1], (*bestp)[4], (*bestp)[5], r.v[3], r.v[7], r.v[0], r.v[1], r.v[4], r.v[5]); } }
        if (ok) { bool same = true; for (int q = 0; q < r.n; q++) same &= (*bestp)[q] == r.v[q]; tstate[i] = same ? 2 : 1; }
        if (!ok) tgroup_bad[r.group] = true; } }
    Keyer ky; std::map<int, Affine> slot_rot; size_t ri = 0;
    for (const auto& r : recs) { const size_t idx = ri++;
        Key key{}; bool has_key = false; if (counted(r)) { key = ky.next(r); has_key = true; }
        if (r.kind == 3) {   // light words (view space): positions as points, directions as vectors, moved by the camera's half step like the static world
            // (2026-10-12: lit surfaces flashed in the in-between pictures of camera swings: the lights stayed in the next real frame's view space)
            static const bool nolight = getenv("TAK2_INTERP_NOLIGHT") != nullptr;
            if (nolight || !r.persp || r.off < at || r.off + r.len > buf.size()) continue;
            o.insert(o.end(), buf.begin() + at, buf.begin() + r.off);
            float out[16]; memcpy(out, r.v, sizeof out);
            for (int w0 = 0; w0 < r.n; w0++) { const int a0 = r.xa + w0 - 0x600, li = a0 & 15; if (li != 10 && li != 13) continue; if (w0 + 2 >= r.n) continue;
                const float x = r.v[w0], y = r.v[w0 + 1], z = r.v[w0 + 2]; const float tr = li == 10 ? 1.f : 0.f;
                out[w0] = half.m[0] * x + half.m[1] * y + half.m[2] * z + tr * half.m[3]; out[w0 + 1] = half.m[4] * x + half.m[5] * y + half.m[6] * z + tr * half.m[7];
                out[w0 + 2] = half.m[8] * x + half.m[9] * y + half.m[10] * z + tr * half.m[11]; }
            o.push_back(0x10); put_be32(o, (uint32_t)(r.n - 1) << 16 | r.xa); for (int k = 0; k < r.n; k++) { uint32_t w; memcpy(&w, &out[k], 4); put_be32(o, w); }
            long d = (long)(5 + 4 * r.n) - (long)r.len; if (lo >= 0 && (long)r.off < lo) shift += d; if (edits) edits->push_back({r.off, d});
            at = r.off + r.len; continue; }
        if (r.kind == 2) {   // texture matrix: halfway (tex_half), or exactly as in the next real frame (the command list's own load, left as it is)
            if (!tprev || !r.main || r.off < at || r.off + r.len > buf.size()) continue;
            const bool frz = frozen && frozen->count(r.group), bad = tgroup_bad.count(r.group) > 0;
            { static const bool dbg = getenv("TAK2_TEXWHY") != nullptr; static int shown = 0; if (dbg && tstate[idx] == 1 && (frz || bad) && shown < 200) { shown++; fprintf(stderr, "[texwhy] held (%s): group %u xa %02X\n", frz ? "frozen draw: vertex data not blendable" : "another matrix of the draw", r.group, r.xa); } }
            if (frz || bad || tstate[idx] != 1) { if (st) (tstate[idx] == 2 && !frz && !bad ? st->tex_same : st->tex_held)++; continue; }
            if (st) st->tex_blend++;
            o.insert(o.end(), buf.begin() + at, buf.begin() + r.off);
            o.push_back(0x10); put_be32(o, (uint32_t)(r.n - 1) << 16 | r.xa); for (int k = 0; k < r.n; k++) { uint32_t w; memcpy(&w, &tout[idx][k], 4); put_be32(o, w); }
            long d = (long)(5 + 4 * r.n) - (long)r.len; if (lo >= 0 && (long)r.off < lo) shift += d; if (edits) edits->push_back({r.off, d});
            at = r.off + r.len; continue; }
        if (!r.main || !r.persp || r.off < at || r.off + r.len > buf.size()) continue;
        o.insert(o.end(), buf.begin() + at, buf.begin() + r.off);
        float out[12]; int cnt = r.kind == 0 ? 12 : 9;
        if (r.kind == 0 && frozen && frozen->count(r.group)) {   // a draw whose vertex data could not be blended (reused particle slots): exactly as in the real frame
            memcpy(out, r.v, 48); Affine id{}; id.m[0] = id.m[5] = id.m[10] = 1.f; slot_rot[r.xa / 4] = id; }
        else if (r.kind == 0) {
            Affine m; memcpy(m.m, r.v, sizeof m.m); Affine h = half; bool own = false;
            bool lerped = false; Affine t{};
            if (prev && has_key && own_ok[idx] && !group_bad.count(r.group)) { Affine inv;
                if (pmatch[idx] && inverse(m, inv)) {
                    const Affine& mp = *pmatch[idx]; Affine d = mul(mp, inv); Affine cam = mul(half, half), ci;   // cam ~ the camera's full delta
                    // the object's own motion: its origin (view space) against where the camera alone would have put it, and its rotation relative to the camera
                    float ox = mp.m[3] - (cam.m[0] * m.m[3] + cam.m[1] * m.m[7] + cam.m[2] * m.m[11] + cam.m[3]), oy = mp.m[7] - (cam.m[4] * m.m[3] + cam.m[5] * m.m[7] + cam.m[6] * m.m[11] + cam.m[7]),
                          oz = mp.m[11] - (cam.m[8] * m.m[3] + cam.m[9] * m.m[7] + cam.m[10] * m.m[11] + cam.m[11]);
                    const float omove = std::sqrt(ox * ox + oy * oy + oz * oz); const float orot = inverse(cam, ci) ? angle_deg(mul(d, ci)) : angle_deg(d);
                    if (omove > kObjMaxMove || !(orot <= obj_max_deg())) { if (st) { st->toofar++; static int shown = 0; if (getenv("TAK2_INTERPDBG") && shown < 12) { shown++; fprintf(stderr, "[interpdbg] too far: dl %08X xa %02X ord %d move %.3f rot %.1f t %.2f %.2f %.2f\n", key.dl, key.xa, key.ord, omove, orot, m.m[3], m.m[7], m.m[11]); } } }
                    else if (rigid(d)) { h = halfway(d); own = true; }
                    else if (orot <= 20.f) { for (int q = 0; q < 12; q++) t.m[q] = 0.5f * (mp.m[q] + m.m[q]); lerped = own = true; h = halfway(cam); }   // scaled (squash / stretch): plain lerp of the two matrices
                    else if (st) st->nonrigid++;
                } else if (st) st->unmatched++; }
            if (st) (own ? st->objects : st->camera)++;
            slot_rot[r.xa / 4] = h; if (!lerped) t = mul(h, m); memcpy(out, t.m, sizeof out); }
        else { auto it = slot_rot.find((r.xa - 0x400) / 3); const Affine& h = it != slot_rot.end() ? it->second : half;
            for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) out[i * 3 + j] = h.m[i * 4] * r.v[j] + h.m[i * 4 + 1] * r.v[3 + j] + h.m[i * 4 + 2] * r.v[6 + j]; }
        o.push_back(0x10); put_be32(o, (uint32_t)(cnt - 1) << 16 | r.xa); for (int k = 0; k < cnt; k++) { uint32_t w; memcpy(&w, &out[k], 4); put_be32(o, w); }
        long d = (long)(5 + 4 * cnt) - (long)r.len; if (lo >= 0 && (long)r.off < lo) shift += d; if (edits) edits->push_back({r.off, d});
        at = r.off + r.len;
    }
    o.insert(o.end(), buf.begin() + at, buf.end());
    if (look_off && lo >= 0) *look_off = lo + shift;
    return o; }
}

namespace interp {
inline float rdf(const uint8_t* p) { uint32_t w = (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; float f; memcpy(&f, &w, 4); return f; }
inline void wrf(uint8_t* p, float f) { uint32_t w; memcpy(&w, &f, 4); p[0] = w >> 24; p[1] = w >> 16; p[2] = w >> 8; p[3] = w; }
constexpr float kVtxMaxMove = 2.f, kArrMaxMove = 0.5f;   // a vertex moving more than this in one tick (a particle that respawned) keeps its current position
// halfway positions: per vertex, (prev + cur) / 2 when both ticks have the array with the same size / format and the vertex moved little; big-endian
// f32, s16, u16, s8, u8 components (GX POS formats 4, 3, 2, 1, 0). Returns null when nothing changed (static data: the original pointer stays).
inline std::shared_ptr<std::vector<uint8_t>> blend(const ArrRec& prev, const ArrRec& cur, int* moved = nullptr) {
    if (!prev.data || !cur.data || prev.size != cur.size || prev.stride != cur.stride || prev.fmt != cur.fmt || prev.comps != cur.comps || !cur.stride) return nullptr;
    const auto& a = *prev.data; const auto& b = *cur.data; if (a.size() != b.size() || memcmp(a.data(), b.data(), a.size()) == 0) return nullptr;
    const int cs = cur.fmt == 4 ? 4 : (cur.fmt >= 2 ? 2 : 1);
    auto rd = [&](const uint8_t* q) -> float { switch (cur.fmt) { case 4: return rdf(q); case 3: return (float)(int16_t)(q[0] << 8 | q[1]); case 2: return (float)(uint16_t)(q[0] << 8 | q[1]); case 1: return (float)(int8_t)q[0]; default: return (float)q[0]; } };
    // the array must move as one smooth field (an animated mesh): every changed vertex < kArrMaxMove and the largest move <= 3x the median + 0.05.
    // A particle buffer whose slots were reused or reordered fails, and then the whole array stays at the current tick (blending its vertices would
    // join corners of different particles into long streaks: seen in Dream Fortress, 2026-10-12).
    std::vector<float> dist; std::vector<size_t> where;
    for (size_t v = 0; v + (size_t)cs * cur.comps <= b.size(); v += cur.stride) {
        if (memcmp(&a[v], &b[v], (size_t)cs * cur.comps) == 0) continue;
        float d2 = 0; for (int c = 0; c < cur.comps; c++) { float x = rd(&a[v + c * cs]) - rd(&b[v + c * cs]); d2 += x * x; }
        if (!(d2 == d2)) return nullptr; dist.push_back(std::sqrt(d2)); where.push_back(v);
    }
    if (dist.empty()) return nullptr;
    std::vector<float> sd = dist; std::nth_element(sd.begin(), sd.begin() + sd.size() / 2, sd.end()); const float med = sd[sd.size() / 2];
    const float mx = *std::max_element(dist.begin(), dist.end());
    if (cur.fmt == 4 && (mx > kArrMaxMove || mx > 3.f * med + 0.05f)) return nullptr;
    auto out = std::make_shared<std::vector<uint8_t>>(b); auto& o = *out;
    for (size_t v : where) for (int c = 0; c < cur.comps; c++) { float h = 0.5f * (rd(&a[v + c * cs]) + rd(&b[v + c * cs])); uint8_t* q = &o[v + c * cs];
        switch (cur.fmt) { case 4: wrf(q, h); break; case 3: case 2: { int iv = (int)std::lround(h); q[0] = (uint8_t)(iv >> 8); q[1] = (uint8_t)iv; break; } default: q[0] = (uint8_t)(int)std::lround(h); } }
    if (moved) *moved = (int)where.size(); return out; }
// step 3b: draws whose positions are sent inline (GX direct attribute: CPU-skinned characters, effects written per frame); `off` = start of the vertex
// data in the frame's bytes
struct DrawRec { uint32_t off = 0, count = 0, vs = 0, posoff = 0; uint8_t fmt = 0, comps = 0; bool main = false; };
// blend the inline positions of matched draws (same order among the frame's direct draws, same count / vertex size / format) in the in-between list
inline void blend_direct(std::vector<uint8_t>& between, const std::vector<uint8_t>& prevbuf, const std::vector<DrawRec>& prevd, const std::vector<uint8_t>& curbuf,
                         const std::vector<DrawRec>& curd, const std::vector<std::pair<uint32_t, long>>& edits, int* draws = nullptr, int* verts = nullptr) {
    std::vector<const DrawRec*> pv; for (const auto& d : prevd) if (d.main) pv.push_back(&d);
    size_t pi = 0, mi = 0; long grow = 0;
    for (const auto& d : curd) {
        if (!d.main) continue; const DrawRec* p = pi < pv.size() ? pv[pi] : nullptr; pi++;
        while (mi < edits.size() && edits[mi].first < d.off) grow += edits[mi++].second;
        if (!p || p->count != d.count || p->vs != d.vs || p->fmt != d.fmt || p->comps != d.comps || p->posoff != d.posoff) continue;
        const int cs = d.fmt == 4 ? 4 : (d.fmt >= 2 ? 2 : 1); const size_t bo = (size_t)((long)d.off + grow);
        if ((size_t)p->off + (size_t)p->count * p->vs > prevbuf.size() || (size_t)d.off + (size_t)d.count * d.vs > curbuf.size() || bo + (size_t)d.count * d.vs > between.size()) continue;
        if (memcmp(&between[bo], &curbuf[d.off], (size_t)d.count * d.vs) != 0) continue;   // exactly the real frame's vertex data at that place, or no blend
        int nm = 0;
        for (uint32_t v = 0; v < d.count; v++) {
            const uint8_t* a = &prevbuf[p->off + (size_t)v * p->vs + p->posoff]; const uint8_t* b = &curbuf[d.off + (size_t)v * d.vs + d.posoff]; uint8_t* o = &between[bo + (size_t)v * d.vs + d.posoff];
            if (memcmp(a, b, (size_t)cs * d.comps) == 0) continue;
            float pa[3] = {}, pb[3] = {}, d2 = 0;
            for (int c = 0; c < d.comps; c++) { const uint8_t* qa = a + c * cs; const uint8_t* qb = b + c * cs;
                switch (d.fmt) { case 4: pa[c] = rdf(qa); pb[c] = rdf(qb); break; case 3: pa[c] = (int16_t)(qa[0] << 8 | qa[1]); pb[c] = (int16_t)(qb[0] << 8 | qb[1]); break;
                    case 2: pa[c] = (uint16_t)(qa[0] << 8 | qa[1]); pb[c] = (uint16_t)(qb[0] << 8 | qb[1]); break; case 1: pa[c] = (int8_t)qa[0]; pb[c] = (int8_t)qb[0]; break; default: pa[c] = qa[0]; pb[c] = qb[0]; }
                d2 += (pa[c] - pb[c]) * (pa[c] - pb[c]); }
            if (d.fmt == 4 && !(d2 <= kVtxMaxMove * kVtxMaxMove)) continue;
            for (int c = 0; c < d.comps; c++) { float h = 0.5f * (pa[c] + pb[c]); uint8_t* q = o + c * cs;
                switch (d.fmt) { case 4: wrf(q, h); break; case 3: case 2: { int iv = (int)std::lround(h); q[0] = (uint8_t)(iv >> 8); q[1] = (uint8_t)iv; break; } default: q[0] = (uint8_t)(int)std::lround(h); } }
            nm++;
        }
        if (nm) { if (draws) (*draws)++; if (verts) *verts += nm; }
    }
}
using AKey = std::pair<uint32_t, int>;   // (guest address, order of emissions of that address in the main segment)
inline std::map<AKey, ArrRec> akeyed(const std::vector<ArrRec>& recs) { std::map<AKey, ArrRec> k; std::map<uint32_t, int> ord; for (const auto& r : recs) if (r.main) k[{r.addr, ord[r.addr]++}] = r; return k; }
// point the in-between list (built from the same frame: array commands sit at the same offsets plus the matrix rewrites' growth) at blended arrays
// `edits`: build()'s replacements (offset in the real frame's list, size change), in list order: offsets of the real list map into the in-between one
// by the sum of the changes before them. (2026-10-12: these passes assumed every main perspective record was re-emitted as a 12 / 9 word write; with
// texture / light records in the list that put the array pointer patch at wrong offsets, over other commands: draw overruns and bad texture pointers)
inline void patch_arrays(std::vector<uint8_t>& between, const std::vector<uint8_t>& curbuf, const std::vector<std::pair<uint32_t, long>>& edits, const std::vector<ArrRec>& arecs, const std::map<AKey, ArrRec>& prev,
                         std::vector<std::shared_ptr<std::vector<uint8_t>>>& keep, int* arrays = nullptr, int* verts = nullptr) {
    std::map<uint32_t, int> ord; size_t mi = 0; long grow = 0; std::vector<const ArrRec*> byorder;
    for (const auto& r : arecs) {
        if (!r.main) continue; AKey key{r.addr, ord[r.addr]++};
        while (mi < edits.size() && edits[mi].first < r.off) grow += edits[mi++].second;
        const ArrRec* pr = nullptr; auto it = prev.find(key); if (it != prev.end()) pr = &it->second;
        else {   // double-buffered data (a skinned mesh written to buffer A on even ticks, B on odd ones): the same position in the frame's array order
            if (byorder.empty()) for (const auto& kv : prev) byorder.push_back(&kv.second);
            int idx = -1, n = 0; for (const auto& q : arecs) { if (!q.main) continue; if (&q == &r) { idx = n; break; } n++; }
            std::vector<const ArrRec*> po; for (const auto* q : byorder) po.push_back(q);
            std::sort(po.begin(), po.end(), [](const ArrRec* x, const ArrRec* y) { return x->off < y->off; });
            if (idx >= 0 && idx < (int)po.size() && po[idx]->size == r.size && po[idx]->stride == r.stride && po[idx]->fmt == r.fmt && po[idx]->addr != r.addr) pr = po[idx];
        }
        if (!pr) continue;
        int nm = 0; auto bl = blend(*pr, r, &nm); if (!bl) continue;
        size_t at = (size_t)((long)r.off + grow) + 3; if (at + 8 > between.size() || between[at - 3] != 0x50) continue;
        if ((size_t)r.off + 11 > curbuf.size() || memcmp(&between[at - 3], &curbuf[r.off], 11) != 0) continue;   // exactly the real frame's array command, or no patch
        uint64_t ptr = (uint64_t)(uintptr_t)bl->data(); for (int b = 0; b < 8; b++) between[at + b] = (uint8_t)(ptr >> (56 - 8 * b));   // the command's host pointer, big-endian as GxFifo::w64 writes it
        keep.push_back(bl); if (arrays) (*arrays)++; if (verts) *verts += nm;
    }
}
}

namespace interp {
// draws (groups) whose position data changed between the ticks but cannot be blended: they are drawn in the in-between picture exactly as in the
// following real frame (current data AND current matrices), so a particle effect updates at 30 Hz without jumping back and forth
inline std::set<uint32_t> frozen_groups(const std::vector<ArrRec>& arecs, const std::map<AKey, ArrRec>& prev) {
    std::set<uint32_t> g; std::map<uint32_t, int> ord;
    for (const auto& r : arecs) { if (!r.main) continue; AKey key{r.addr, ord[r.addr]++}; auto it = prev.find(key);
        const ArrRec* pr = it != prev.end() ? &it->second : nullptr;
        bool changed = !pr || !pr->data || !r.data || pr->data->size() != r.data->size() || memcmp(pr->data->data(), r.data->data(), r.data->size()) != 0;
        if (!changed) continue;
        if (pr && blend(*pr, r)) continue;   // blendable: interpolated
        g.insert(r.group); }
    return g; }
}
