// look.cpp - the enhanced 'Look' post-process (2026-10-12): SSAO from the game's depth buffer, soft bloom on bright areas, colour grading (Natural /
// Vivid / Warm) and light sharpening, applied to the 3D scene only. The GX translator marks where a game frame's 3D scene is complete (the first
// orthographic draw after perspective draws, or the display copy: GxFifo::look_offset); shell::present sends the frame's commands up to that point,
// calls look_apply, then sends the rest, so the game's HUD, menus, text, movies and any letterbox are drawn after the pass and stay untouched. Original
// picture mode (F9 / Cmd+G) and Look off never reach this file: no split, no extra passes, the original command stream.
//
// look_apply runs on the present thread inside the frame being recorded:
//   1. aurora::gfx::resolve_pass snapshots the scene colour (single-sample, surface format) and depth (R32Float, reversed Z) and resumes the EFB pass;
//   2. an encoder task (render worker, between passes) renders half-res SSAO + a depth-aware blur and a bloom chain (bright pass, 3 downsamples,
//      3 additive upsamples, RGBA16F) into this file's own textures;
//   3. a custom draw in the resumed EFB pass writes the composite over the scene: colour snapshot, sharpened, x AO, + bloom, graded; alpha kept.
// Depth to distance: GX perspective z_ndc = (p4 z + p5) / -z in [-1, 0], Aurora stores 1 - (z_ndc + 1) (reversed Z), so distance L = p5 / (p4 - d).
#include "shell.h"
#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>

namespace shell {
namespace {
LookSettings g_look; std::mutex g_lookm;
struct Uniforms { float size[4], proj[4], proj2[4], fx[4], fx2[4], src[4]; };   // see the WGSL struct U
constexpr int kJobs = 4, kPasses = 10;
struct Job { wgpu::TextureView color, depth; uint32_t w = 0, h = 0; float proj[6] = {}; LookSettings s; };
Job g_jobs[kJobs]; std::atomic<uint32_t> g_next{0};

const char* kWGSL = R"(
struct U { size: vec4f, proj: vec4f, proj2: vec4f, fx: vec4f, fx2: vec4f, src: vec4f };
@group(0) @binding(0) var<uniform> u: U;
@group(0) @binding(1) var tA: texture_2d<f32>;          // colour snapshot / bloom source level
@group(0) @binding(2) var tDepth: texture_2d<f32>;      // R32Float depth snapshot (unfilterable)
@group(0) @binding(3) var tAO: texture_2d<f32>;
@group(0) @binding(4) var tBloom: texture_2d<f32>;
@group(0) @binding(5) var smp: sampler;
struct VO { @builtin(position) pos: vec4f, @location(0) uv: vec2f };
@vertex fn vs(@builtin(vertex_index) i: u32) -> VO {
  let p = vec2f(f32((i << 1u) & 2u), f32(i & 2u));
  var o: VO; o.pos = vec4f(p * 2.0 - 1.0, 0.0, 1.0); o.uv = vec2f(p.x, 1.0 - p.y); return o;
}
fn dep(px: vec2i) -> f32 { return textureLoad(tDepth, clamp(px, vec2i(0), vec2i(u.size.xy) - vec2i(1)), 0).r; }
fn lin(d: f32) -> f32 { return u.proj.w / (u.proj.z - d); }
fn vpos(uv: vec2f, d: f32) -> vec3f {
  let L = lin(d); let nd = vec2f(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0);
  return vec3f((nd.x + u.proj2.x) * L / u.proj.x, (nd.y + u.proj2.y) * L / u.proj.y, -L);
}
const K = array<vec3f, 12>(vec3f(0.53, 0.22, 0.38), vec3f(-0.41, 0.36, 0.30), vec3f(0.12, -0.58, 0.25), vec3f(-0.27, -0.31, 0.62),
  vec3f(0.71, -0.08, 0.20), vec3f(-0.66, -0.12, 0.31), vec3f(0.05, 0.69, 0.42), vec3f(0.36, 0.47, 0.71),
  vec3f(-0.52, 0.58, 0.55), vec3f(0.48, -0.61, 0.55), vec3f(-0.15, -0.82, 0.48), vec3f(0.81, 0.40, 0.36));
@fragment fn fs_ao(in: VO) -> @location(0) vec4f {
  let px = vec2i(in.uv * u.size.xy); let d = dep(px);
  if (d <= 0.000001 || d >= 0.999999) { return vec4f(1.0); }   // sky / cleared depth, or the near plane
  let P = vpos(in.uv, d); let tx = u.size.zw;
  let pr = vpos(in.uv + vec2f(tx.x, 0.0), dep(px + vec2i(1, 0))); let pl = vpos(in.uv - vec2f(tx.x, 0.0), dep(px - vec2i(1, 0)));
  let pd = vpos(in.uv + vec2f(0.0, tx.y), dep(px + vec2i(0, 1))); let pu = vpos(in.uv - vec2f(0.0, tx.y), dep(px - vec2i(0, 1)));
  let dx = select(P - pl, pr - P, abs(pr.z - P.z) < abs(P.z - pl.z)); let dy = select(P - pu, pd - P, abs(pd.z - P.z) < abs(P.z - pu.z));
  var N = normalize(cross(dx, dy)); if (dot(N, -P) < 0.0) { N = -N; }
  let ang = 6.2831853 * fract(52.9829189 * fract(dot(vec2f(px), vec2f(0.06711056, 0.00583715))));
  let rv = vec3f(cos(ang), sin(ang), 0.37); let T = normalize(rv - N * dot(rv, N)); let B = cross(N, T);
  let R = u.proj2.z; var occ = 0.0;
  for (var i = 0; i < 12; i++) {
    let k = K[i]; let S = P + (T * k.x + B * k.y + N * k.z) * R; let L = -S.z;
    if (L <= 0.01) { continue; }
    let nd = vec2f(u.proj.x * S.x / L - u.proj2.x, u.proj.y * S.y / L - u.proj2.y);
    let suv = vec2f(nd.x * 0.5 + 0.5, 0.5 - nd.y * 0.5);
    if (any(suv < vec2f(0.0)) || any(suv > vec2f(1.0))) { continue; }
    let sd = dep(vec2i(suv * u.size.xy)); if (sd <= 0.000001) { continue; }
    let Ls = lin(sd); let range = smoothstep(0.0, 1.0, R / max(abs(-P.z - Ls), 1e-4));
    occ += select(0.0, 1.0, Ls < L - 0.03 * R) * range;
  }
  let ao = 1.0 - occ / 12.0; return vec4f(ao, ao, ao, 1.0);
}
@fragment fn fs_aoblur(in: VO) -> @location(0) vec4f {   // 5x5 on the half-res AO, weighted by depth similarity (keeps edges)
  let Lc = lin(dep(vec2i(in.uv * u.size.xy))); var acc = 0.0; var wsum = 0.0;
  for (var y = -2; y <= 2; y++) { for (var x = -2; x <= 2; x++) {
    let o = vec2f(f32(x), f32(y)) * u.src.xy; let uv = in.uv + o;
    let Ls = lin(dep(vec2i(uv * u.size.xy))); let w = 1.0 / (1.0 + 40.0 * abs(Ls - Lc) / max(Lc, 1e-3));
    acc += textureSampleLevel(tAO, smp, uv, 0.0).r * w; wsum += w; } }
  let a = acc / max(wsum, 1e-4); return vec4f(a, a, a, 1.0);
}
@fragment fn fs_bright(in: VO) -> @location(0) vec4f {   // half res: 4 bilinear taps of the scene, soft threshold on luminance
  let t = u.src.xy * 0.5;
  let c = (textureSampleLevel(tA, smp, in.uv + vec2f(-t.x, -t.y), 0.0) + textureSampleLevel(tA, smp, in.uv + vec2f(t.x, -t.y), 0.0) +
           textureSampleLevel(tA, smp, in.uv + vec2f(-t.x, t.y), 0.0) + textureSampleLevel(tA, smp, in.uv + vec2f(t.x, t.y), 0.0)).rgb * 0.25;
  let l = dot(c, vec3f(0.2126, 0.7152, 0.0722)); let thr = u.fx.y;
  let w = smoothstep(thr, thr + 0.18, l); return vec4f(c * w * w, 1.0);
}
@fragment fn fs_down(in: VO) -> @location(0) vec4f {   // dual-filter downsample
  let t = u.src.xy;
  let c = textureSampleLevel(tA, smp, in.uv, 0.0) * 4.0 + textureSampleLevel(tA, smp, in.uv + vec2f(-t.x, -t.y), 0.0) + textureSampleLevel(tA, smp, in.uv + vec2f(t.x, -t.y), 0.0) +
          textureSampleLevel(tA, smp, in.uv + vec2f(-t.x, t.y), 0.0) + textureSampleLevel(tA, smp, in.uv + vec2f(t.x, t.y), 0.0);
  return vec4f(c.rgb / 8.0, 1.0);
}
@fragment fn fs_up(in: VO) -> @location(0) vec4f {   // tent upsample, added onto the next larger level (additive blend)
  let t = u.src.xy; var c = vec3f(0.0);
  c += textureSampleLevel(tA, smp, in.uv + vec2f(-t.x, -t.y), 0.0).rgb + textureSampleLevel(tA, smp, in.uv + vec2f(t.x, -t.y), 0.0).rgb;
  c += textureSampleLevel(tA, smp, in.uv + vec2f(-t.x, t.y), 0.0).rgb + textureSampleLevel(tA, smp, in.uv + vec2f(t.x, t.y), 0.0).rgb;
  c += 2.0 * (textureSampleLevel(tA, smp, in.uv + vec2f(-t.x, 0.0), 0.0).rgb + textureSampleLevel(tA, smp, in.uv + vec2f(t.x, 0.0), 0.0).rgb +
              textureSampleLevel(tA, smp, in.uv + vec2f(0.0, -t.y), 0.0).rgb + textureSampleLevel(tA, smp, in.uv + vec2f(0.0, t.y), 0.0).rgb);
  c += 4.0 * textureSampleLevel(tA, smp, in.uv, 0.0).rgb;
  return vec4f(c / 16.0, 1.0);
}
fn grade(c: vec3f, mode: f32) -> vec3f {
  var con = 1.06; var sat = 1.06; var bal = vec3f(1.0);
  if (mode > 0.5 && mode < 1.5) { con = 1.14; sat = 1.30; }
  if (mode > 1.5) { con = 1.05; sat = 1.08; bal = vec3f(1.06, 1.0, 0.91); }
  var g = c * bal; let l = dot(g, vec3f(0.2126, 0.7152, 0.0722));
  g = clamp(mix(vec3f(l), g, sat), vec3f(0.0), vec3f(1.0));
  g = g + 2.0 * (con - 1.0) * g * (1.0 - g) * (2.0 * g - 1.0);   // S-curve: more midtone contrast, black and white stay put (no crushed shadows)
  return clamp(g, vec3f(0.0), vec3f(1.0));
}
@fragment fn fs_comp(in: VO) -> @location(0) vec4f {
  let px = vec2i(in.pos.xy); let mx = vec2i(u.size.xy) - vec2i(1);
  let c0 = textureLoad(tA, clamp(px, vec2i(0), mx), 0); var c = c0.rgb;
  let sh = u.fx.z;
  if (sh > 0.0) {   // unsharp mask on the 4 neighbours, limited so edges do not ring
    let n = textureLoad(tA, clamp(px + vec2i(0, -1), vec2i(0), mx), 0).rgb; let s = textureLoad(tA, clamp(px + vec2i(0, 1), vec2i(0), mx), 0).rgb;
    let e = textureLoad(tA, clamp(px + vec2i(1, 0), vec2i(0), mx), 0).rgb; let w = textureLoad(tA, clamp(px + vec2i(-1, 0), vec2i(0), mx), 0).rgb;
    let lo = min(min(n, s), min(e, w)); let hi = max(max(n, s), max(e, w));
    c = clamp(c + (c - (n + s + e + w) * 0.25) * sh * 1.2, lo * 0.9, hi * 1.1 + vec3f(0.02));
  }
  let ao = textureSampleLevel(tAO, smp, in.uv, 0.0).r; c = c * mix(1.0, ao, u.proj2.w);
  c = c + textureSampleLevel(tBloom, smp, in.uv, 0.0).rgb * u.fx.x;
  if (u.fx.w > 0.0) { c = mix(c, grade(c, u.fx2.x), u.fx.w); }
  return vec4f(clamp(c, vec3f(0.0), vec3f(1.0)), c0.a);
}
)";

struct Res {
    bool init = false; wgpu::ShaderModule mod; wgpu::BindGroupLayout bgl; wgpu::PipelineLayout pl; wgpu::Sampler smp;
    wgpu::RenderPipeline ao, aoblur, bright, down, up;   // fixed formats
    std::unordered_map<uint64_t, wgpu::RenderPipeline> comp;   // per EFB layout
    wgpu::Texture white, black, zero; wgpu::TextureView whiteV, blackV, zeroV;
    uint32_t w = 0, h = 0; wgpu::Texture aoT, aoB, lv[4]; wgpu::TextureView aoTV, aoBV, lvV[4];
    wgpu::Buffer ubuf[kJobs][kPasses];
} R;
wgpu::RenderPipeline make_pipe(const wgpu::Device& dev, const char* fs, wgpu::TextureFormat fmt, bool add) {
    wgpu::BlendState bl{.color = {.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::One, .dstFactor = wgpu::BlendFactor::One},
                        .alpha = {.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::One, .dstFactor = wgpu::BlendFactor::Zero}};
    wgpu::ColorTargetState ct{.format = fmt, .blend = add ? &bl : nullptr};
    wgpu::FragmentState fst{.module = R.mod, .entryPoint = fs, .targetCount = 1, .targets = &ct};
    wgpu::RenderPipelineDescriptor d{.label = fs, .layout = R.pl, .vertex = {.module = R.mod, .entryPoint = "vs"}, .fragment = &fst};
    return dev.CreateRenderPipeline(&d);
}
wgpu::Texture tex(const wgpu::Device& dev, uint32_t w, uint32_t h, wgpu::TextureFormat f, const char* label) {
    wgpu::TextureDescriptor d{.label = label, .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst, .size = {w, h, 1}, .format = f};
    return dev.CreateTexture(&d);
}
void init_res(const wgpu::Device& dev, const wgpu::Queue& q) {
    if (R.init) return; R.init = true;
    wgpu::ShaderSourceWGSL src; src.code = kWGSL;
    wgpu::ShaderModuleDescriptor md{.nextInChain = &src, .label = "tak2 look"}; R.mod = dev.CreateShaderModule(&md);
    wgpu::BindGroupLayoutEntry e[6] = {};
    e[0] = {.binding = 0, .visibility = wgpu::ShaderStage::Fragment | wgpu::ShaderStage::Vertex, .buffer = {.type = wgpu::BufferBindingType::Uniform}};
    e[1] = {.binding = 1, .visibility = wgpu::ShaderStage::Fragment, .texture = {.sampleType = wgpu::TextureSampleType::Float}};
    e[2] = {.binding = 2, .visibility = wgpu::ShaderStage::Fragment, .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat}};
    e[3] = {.binding = 3, .visibility = wgpu::ShaderStage::Fragment, .texture = {.sampleType = wgpu::TextureSampleType::Float}};
    e[4] = {.binding = 4, .visibility = wgpu::ShaderStage::Fragment, .texture = {.sampleType = wgpu::TextureSampleType::Float}};
    e[5] = {.binding = 5, .visibility = wgpu::ShaderStage::Fragment, .sampler = {.type = wgpu::SamplerBindingType::Filtering}};
    wgpu::BindGroupLayoutDescriptor bd{.entryCount = 6, .entries = e}; R.bgl = dev.CreateBindGroupLayout(&bd);
    wgpu::PipelineLayoutDescriptor pd{.bindGroupLayoutCount = 1, .bindGroupLayouts = &R.bgl}; R.pl = dev.CreatePipelineLayout(&pd);
    wgpu::SamplerDescriptor sd{.addressModeU = wgpu::AddressMode::ClampToEdge, .addressModeV = wgpu::AddressMode::ClampToEdge, .magFilter = wgpu::FilterMode::Linear, .minFilter = wgpu::FilterMode::Linear};
    R.smp = dev.CreateSampler(&sd);
    R.ao = make_pipe(dev, "fs_ao", wgpu::TextureFormat::RGBA8Unorm, false); R.aoblur = make_pipe(dev, "fs_aoblur", wgpu::TextureFormat::RGBA8Unorm, false);
    R.bright = make_pipe(dev, "fs_bright", wgpu::TextureFormat::RGBA16Float, false); R.down = make_pipe(dev, "fs_down", wgpu::TextureFormat::RGBA16Float, false);
    R.up = make_pipe(dev, "fs_up", wgpu::TextureFormat::RGBA16Float, true);
    auto one = [&](wgpu::TextureFormat f, const void* px, uint32_t bpp, wgpu::Texture& t, wgpu::TextureView& v) {
        t = tex(dev, 1, 1, f, "look dummy"); v = t.CreateView();
        wgpu::TexelCopyTextureInfo ti{.texture = t}; wgpu::TexelCopyBufferLayout bl{.bytesPerRow = bpp, .rowsPerImage = 1}; wgpu::Extent3D ex{1, 1, 1};
        q.WriteTexture(&ti, px, bpp, &bl, &ex); };
    const uint8_t w8[4] = {255, 255, 255, 255}, b8[4] = {0, 0, 0, 255}; const float z32 = 0.f;
    one(wgpu::TextureFormat::RGBA8Unorm, w8, 4, R.white, R.whiteV); one(wgpu::TextureFormat::RGBA8Unorm, b8, 4, R.black, R.blackV); one(wgpu::TextureFormat::R32Float, &z32, 4, R.zero, R.zeroV);
    for (auto& jb : R.ubuf) for (auto& b : jb) { wgpu::BufferDescriptor d{.usage = wgpu::BufferUsage::Uniform | wgpu::BufferUsage::CopyDst, .size = 256}; b = dev.CreateBuffer(&d); }
}
void size_res(const wgpu::Device& dev, uint32_t w, uint32_t h) {
    if (R.w == w && R.h == h && R.aoT) return;
    R.w = w; R.h = h; uint32_t hw = std::max(1u, w / 2), hh = std::max(1u, h / 2);
    R.aoT = tex(dev, hw, hh, wgpu::TextureFormat::RGBA8Unorm, "look ao"); R.aoB = tex(dev, hw, hh, wgpu::TextureFormat::RGBA8Unorm, "look ao blur");
    R.aoTV = R.aoT.CreateView(); R.aoBV = R.aoB.CreateView();
    for (int i = 0; i < 4; i++) { uint32_t s = 2u << i; R.lv[i] = tex(dev, std::max(1u, w / s), std::max(1u, h / s), wgpu::TextureFormat::RGBA16Float, "look bloom"); R.lvV[i] = R.lv[i].CreateView(); }
}
wgpu::BindGroup group(const wgpu::Device& dev, const wgpu::Buffer& ub, const wgpu::TextureView& a, const wgpu::TextureView& depth, const wgpu::TextureView& ao, const wgpu::TextureView& bloom) {
    wgpu::BindGroupEntry e[6] = {};
    e[0] = {.binding = 0, .buffer = ub, .size = sizeof(Uniforms)}; e[1] = {.binding = 1, .textureView = a}; e[2] = {.binding = 2, .textureView = depth};
    e[3] = {.binding = 3, .textureView = ao}; e[4] = {.binding = 4, .textureView = bloom}; e[5] = {.binding = 5, .sampler = R.smp};
    wgpu::BindGroupDescriptor d{.layout = R.bgl, .entryCount = 6, .entries = e}; return dev.CreateBindGroup(&d);
}
Uniforms base_uniforms(const Job& j) {
    Uniforms u{}; u.size[0] = (float)j.w; u.size[1] = (float)j.h; u.size[2] = 1.f / j.w; u.size[3] = 1.f / j.h;
    u.proj[0] = j.proj[0]; u.proj[1] = j.proj[2]; u.proj[2] = j.proj[4]; u.proj[3] = j.proj[5];
    u.proj2[0] = j.proj[1]; u.proj2[1] = j.proj[3]; u.proj2[2] = 0.55f; u.proj2[3] = j.s.ssao * 0.85f;
    u.fx[0] = j.s.bloom * 0.7f; u.fx[1] = 0.80f; u.fx[2] = j.s.sharpen; u.fx[3] = j.s.grade; u.fx2[0] = (float)j.s.grade_mode;
    return u;
}
void pass(const wgpu::CommandEncoder& cmd, const wgpu::TextureView& target, bool load, const wgpu::RenderPipeline& p, const wgpu::BindGroup& bg, const char* label) {
    wgpu::RenderPassColorAttachment ca{.view = target, .loadOp = load ? wgpu::LoadOp::Load : wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 1}};
    wgpu::RenderPassDescriptor d{.label = label, .colorAttachmentCount = 1, .colorAttachments = &ca};
    auto rp = cmd.BeginRenderPass(&d); rp.SetPipeline(p); rp.SetBindGroup(0, bg); rp.Draw(3); rp.End();
}
void task_cb(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* payload, size_t, void*) {
    uint32_t ji; memcpy(&ji, payload, 4); Job& j = g_jobs[ji % kJobs];
    init_res(ctx.device, ctx.queue); size_res(ctx.device, j.w, j.h);
    Uniforms u = base_uniforms(j); int slot = 0;
    auto ub = [&](float sx, float sy) { Uniforms v = u; v.src[0] = sx; v.src[1] = sy; ctx.queue.WriteBuffer(R.ubuf[ji % kJobs][slot], 0, &v, sizeof v); return R.ubuf[ji % kJobs][slot++]; };
    ctx.queue.WriteBuffer(R.ubuf[ji % kJobs][kPasses - 1], 0, &u, sizeof u);   // the composite's
    const wgpu::TextureView& depth = j.depth ? j.depth : R.zeroV;
    if (j.s.ssao > 0.f && j.depth) {
        pass(cmd, R.aoTV, false, R.ao, group(ctx.device, ub(0, 0), R.blackV, depth, R.whiteV, R.blackV), "look ssao");
        pass(cmd, R.aoBV, false, R.aoblur, group(ctx.device, ub(2.f / j.w, 2.f / j.h), R.blackV, depth, R.aoTV, R.blackV), "look ssao blur");
    }
    if (j.s.bloom > 0.f) {
        pass(cmd, R.lvV[0], false, R.bright, group(ctx.device, ub(1.f / j.w, 1.f / j.h), j.color, depth, R.whiteV, R.blackV), "look bloom bright");
        for (int i = 1; i < 4; i++) { uint32_t s = 1u << i; pass(cmd, R.lvV[i], false, R.down, group(ctx.device, ub((float)s / j.w, (float)s / j.h), R.lvV[i - 1], depth, R.whiteV, R.blackV), "look bloom down"); }
        for (int i = 3; i >= 1; i--) { uint32_t s = 2u << i; pass(cmd, R.lvV[i - 1], true, R.up, group(ctx.device, ub((float)s / j.w, (float)s / j.h), R.lvV[i], depth, R.whiteV, R.blackV), "look bloom up"); }
    }
}
void draw_cb(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& rp, const void* payload, size_t, void*) {
    uint32_t ji; memcpy(&ji, payload, 4); Job& j = g_jobs[ji % kJobs];
    init_res(ctx.device, ctx.queue); size_res(ctx.device, j.w, j.h);
    const auto& L = ctx.layout; auto it = R.comp.find(L.key);
    if (it == R.comp.end()) {   // the composite pipeline matches the EFB pass: its colour attachments (only the scene colour is written), depth, MSAA
        wgpu::ColorTargetState ct[aurora::gfx::MaxColorAttachments];
        for (uint32_t i = 0; i < L.colorAttachmentCount; i++) ct[i] = {.format = L.colorAttachments[i].format, .writeMask = i == aurora::gfx::SceneColorAttachmentIndex ? wgpu::ColorWriteMask::All : wgpu::ColorWriteMask::None};
        wgpu::FragmentState fst{.module = R.mod, .entryPoint = "fs_comp", .targetCount = L.colorAttachmentCount, .targets = ct};
        wgpu::DepthStencilState ds{.format = L.depthStencilFormat, .depthWriteEnabled = wgpu::OptionalBool::False, .depthCompare = wgpu::CompareFunction::Always};
        wgpu::RenderPipelineDescriptor d{.label = "look composite", .layout = R.pl, .vertex = {.module = R.mod, .entryPoint = "vs"},
                                         .depthStencil = L.depthStencilFormat != wgpu::TextureFormat::Undefined ? &ds : nullptr, .multisample = {.count = L.sampleCount}, .fragment = &fst};
        it = R.comp.emplace(L.key, ctx.device.CreateRenderPipeline(&d)).first;
    }
    const bool ao = j.s.ssao > 0.f && j.depth, bl = j.s.bloom > 0.f;
    auto bg = group(ctx.device, R.ubuf[ji % kJobs][kPasses - 1], j.color, j.depth ? j.depth : R.zeroV, ao ? R.aoBV : R.whiteV, bl ? R.lvV[0] : R.blackV);
    const uint32_t tw = L.colorAttachments[0].width ? L.colorAttachments[0].width : j.w, th = L.colorAttachments[0].height ? L.colorAttachments[0].height : j.h;
    rp.SetViewport(0, 0, (float)tw, (float)th, 0, 1); rp.SetScissorRect(0, 0, tw, th);
    rp.SetPipeline(it->second); rp.SetBindGroup(0, bg); rp.Draw(3);
}
aurora::gfx::EncoderTaskId g_task = aurora::gfx::InvalidEncoderTask; aurora::gfx::DrawTypeId g_draw = aurora::gfx::InvalidDrawType;
}

void preset_look(const LookSettings& s) { std::lock_guard<std::mutex> lk(g_lookm); g_look = s; }
void set_look_settings(const LookSettings& s) { preset_look(s); }
const LookSettings& look_settings() { return g_look; }
bool look_active() { return g_look.ssao > 0.f || g_look.bloom > 0.f || g_look.grade > 0.f || g_look.sharpen > 0.f; }

void look_apply(const float proj[6]) {
    if (g_task == aurora::gfx::InvalidEncoderTask) {
        aurora::gfx::EncoderTaskDescriptor td{.label = "tak2 look", .callback = task_cb}; g_task = aurora::gfx::register_encoder_task_type(td);
        aurora::gfx::DrawTypeDescriptor dd{.label = "tak2 look composite", .draw = draw_cb}; g_draw = aurora::gfx::register_draw_type(dd);
    }
    LookSettings s; { std::lock_guard<std::mutex> lk(g_lookm); s = g_look; }
    const bool persp = proj[4] != 0.f || proj[5] != 0.f;
    aurora::gfx::ResolvedTargets rt;
    if (!aurora::gfx::resolve_pass({.color = true, .depth = s.ssao > 0.f && persp}, rt) || !rt.color) return;
    uint32_t ji = g_next.fetch_add(1) % kJobs; Job& j = g_jobs[ji];
    j.color = rt.color; j.depth = rt.depth; j.w = rt.width; j.h = rt.height; memcpy(j.proj, proj, sizeof j.proj); j.s = s;
    if (!persp) j.s.ssao = 0.f;
    aurora::gfx::push_encoder_task(g_task, &ji, sizeof ji);
    aurora::gfx::push_custom_draw(g_draw, &ji, sizeof ji);
}
}
