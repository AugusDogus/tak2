#ifndef TAK_TEXT_801EA1A8_CPP_INCLUDED
#define TAK_TEXT_801EA1A8_CPP_INCLUDED

// Avatar collision query solver cluster - `fn_801EA1A8` (0x801EA1A8, size 0x6844).
//
// This unit is intentionally split ahead of a full decomp: the FMADD-heavy contact/world
// transform at asm label `.L_801ECBB4` (0x801ECBB4..0x801ECCC6, inclusive of the nine
// `stfs` stores into `0x268..0x288(r1)`) is the most compiler-fragile slab in the solver.
// The helper below encodes the same multiply-add schedule as readable column/dot products
// so later porting can `dont_inline` call it or fold it back with matching pragmas.
//
// Assembly ground truth: `build/G2FE78/asm/auto_01_80182EF8_text.s` inside `fn_801EA1A8`.
//
// --- `fn_801EA1A8` parameters and return bitfield (contract slice) ---
//
// Inputs (Gekko ABI, entry 0x801EA1A8):
// - r3: collision / query world context. Callers typically load `lwz r3, 0xc8(host)` (fn_801DD354
//   @ 0x801DD394). Cached in r18 (`mr r18, r3` @ 0x801EA25C) for long-lived address arithmetic
//   (e.g. 0x5a4(r18) contact tables).
// - r4: caller scratch / out block. Pointer spilled to 0x2b0(r1) (`stw r4, 0x2b0(r1)` @ 0x801EA2AC).
//   In fn_801DD354 the caller stores the fn_802AB650 handle at scratch+0 before the call (`stw r28, 8(r1)`
//   with `addi r4, r1, 8` @ 0x801DD398..0x801DD3A0).
// - f1: first float query scalar after wrapper shuffles; copied to f27 (`fmr f27, f1` @ 0x801EA264).
//   In fn_801DD354 this is the second fn_802AB6B8 result (the first is moved into f2 via `fmr f2, f31`).
// - f2: second float scalar; copied to f26 (`fmr f26, f2` @ 0x801EA27C). In fn_801DD354 this is the
//   first fn_802AB6B8 read (`fmr f31, f1` then `fmr f2, f31` before `bl fn_801EA1A8`).
//
// Return (0x801F09BC..0x801F09E8):
// - Accumulated in r20 from `li r20, 0` @ 0x801EA1D4, returned as `mr r3, r20` @ 0x801F09BC.
// - Bits are ORed in as the four major query-slab loops complete; each slab uses the same r28 success
//   latch (`li r28, 1` vs `cmpwi r28, 0` then `ori r20, r20, <bit>`). A distinct 0x10 path covers
//   material / table-slot work around 0x801EFAA8.
//
// Direct callers (`bl fn_801EA1A8`):
// - fn_801DD354 @ 0x801DD3A4: passes flags through to fn_802AB564 with no extra masking.
// - fn_80121EBC @ 0x801224A4: movement / grounding:
//     - `rlwinm r0, r3, 0, 28, 30` @ 0x801224A8 extracts three contiguous bits (Book I PPC, mb=28 me=30);
//       followed by `cmpwi r0, 0xE` @ 0x801224AC. With that decode the field is only 0..7, so the beq
//       fall-through is unreachable if the immediate is truly 0xE; the bne arm @ 0x801224C4 always runs
//       for the rlwinm result. Intent: branch on a small bit window of the flags; re-check if DOL differs.
//     - `andi. r0, r3, 0x20` @ 0x801224C8 tests AVATAR_COLLISION_QUERY_FLAG_LAST_SLAB_FAIL before a
//       large recovery block.
//
// Bit constants below match `ori r20, r20, imm` / `li r20, imm` sites in `fn_801EA1A8` (same numeric
// values also appear on `li r20` reset paths inside each slab).
enum AvatarCollisionQueryFlags {
    AVATAR_COLLISION_QUERY_FLAG_SLAB0_FAIL = 0x2,
    AVATAR_COLLISION_QUERY_FLAG_SLAB1_FAIL = 0x4,
    AVATAR_COLLISION_QUERY_FLAG_SLAB2_FAIL = 0x8,
    AVATAR_COLLISION_QUERY_FLAG_MATERIAL_OR_SLOT = 0x10,
    AVATAR_COLLISION_QUERY_FLAG_LAST_SLAB_FAIL = 0x20,
    AVATAR_COLLISION_QUERY_FLAG_FINAL_PASS_FAIL = 0x40,
};
// Ori / li r20 sites: 0x801ECAC0,0x801ECB28 / 0x801EDA7C,0x801EDAE4 / 0x801EEA38,0x801EEAA0 /
// 0x801EFA40,0x801EFAA0,0x801EFAA8 / 0x801F0348 / 0x801F0994 (epilogue, r28 == 0).

// Stack layout at the slab (offsets from `r1` at 0x801ECBAC):
//   +0x30..+0x50 : 3x3 matrix in row-major order (lfs f3/f4/f5 as column 0, etc.)
//   +0x08        : scalar `contactW` loaded into `f12` on entry to the slab
// `r27` points into stack storage so `lfs 0x4(r27)` / `lfs 0x8(r27)` are the first pair used in
// the slab; the struct below lines up the subsequent `0xc..0x20` loads (see asm).

// Row-major 3x3: rows are (m00,m01,m02), (m10,m11,m12), (m20,m21,m22).
struct AvatarCollisionMat3RowMajor {
    float m00, m01, m02;
    float m10, m11, m12;
    float m20, m21, m22;
};

// Layout matching `lfs` targets from `r27` in the 0x801ECBB4 slab: two vec2 prefixes and
// two full vec3 rows (see asm `0x4/0x8`, then `0xc..0x14`, then `0x18..0x20`).
struct AvatarCollisionContactPatch9 {
    float row0_x;  // +0x4(r27)
    float row0_y;  // +0x8(r27)
    float row1_x;  // +0xc(r27)
    float row1_y;  // +0x10(r27)
    float row1_z;  // +0x14(r27)
    float row2_x;  // +0x18(r27)
    float row2_y;  // +0x1c(r27)
    float row2_z;  // +0x20(r27)
};

// Nine floats written to `sp+0x268` .. `sp+0x288` before the word-copy loop at 0x801ECCC8.
struct AvatarCollisionTransformedContact9 {
    float out0;
    float out1;
    float out2;
    float out3;
    float out4;
    float out5;
    float out6;
    float out7;
    float out8;
};

#pragma dont_inline on
// Mirrors `.L_801ECBB4` .. stores through 0x801ECCC4. `contactW` is `f12` (`lfs 0x8(r1)`).
static void AvatarCollision_TransformContactPatch_801ECBB4(float contactW,
                                                           AvatarCollisionMat3RowMajor const& M,
                                                           AvatarCollisionContactPatch9 const& L,
                                                           AvatarCollisionTransformedContact9* out) {
    float const w = contactW;

    // First triplet: rows use (w, row0_x, row0_y) permuted exactly like the PPC sequence.
    float f0 = L.row0_x * M.m10;
    f0 = w * M.m00 + f0;
    float o0 = L.row0_y * M.m20 + f0;

    f0 = L.row0_x * M.m11;
    f0 = w * M.m01 + f0;
    float o1 = L.row0_y * M.m21 + f0;

    f0 = L.row0_x * M.m12;
    f0 = w * M.m02 + f0;
    float o2 = L.row0_y * M.m22 + f0;

    // Second triplet: `(row1_x, row1_y, row1_z)` maps to `(+0xc,+0x10,+0x14)`.
    float f12 = L.row1_y * M.m10;
    float f13 = L.row1_x * M.m00 + f12;
    float o3 = L.row1_z * M.m20 + f13;

    f12 = L.row1_y * M.m11;
    f13 = L.row1_x * M.m01 + f12;
    float o4 = L.row1_z * M.m21 + f13;

    f12 = L.row1_y * M.m12;
    f13 = L.row1_x * M.m02 + f12;
    float o5 = L.row1_z * M.m22 + f13;

    // Third triplet: `(row2_x, row2_y, row2_z)` at `+0x18..+0x20`.
    f12 = L.row2_y * M.m10;
    f13 = L.row2_x * M.m00 + f12;
    float o6 = L.row2_z * M.m20 + f13;

    f12 = L.row2_y * M.m11;
    f13 = L.row2_x * M.m01 + f12;
    float o7 = L.row2_z * M.m21 + f13;

    f12 = L.row2_y * M.m12;
    f13 = L.row2_x * M.m02 + f12;
    float o8 = L.row2_z * M.m22 + f13;

    out->out0 = o0;
    out->out1 = o1;
    out->out2 = o2;
    out->out3 = o3;
    out->out4 = o4;
    out->out5 = o5;
    out->out6 = o6;
    out->out7 = o7;
    out->out8 = o8;
}
#pragma dont_inline off

// Exported for future inlining/calls from the full `fn_801EA1A8` decomp (same stack layout).
extern "C" void AvatarCollision_TransformContactPatch_Apply(float contactW,
                                                            AvatarCollisionMat3RowMajor const* M,
                                                            AvatarCollisionContactPatch9 const* L,
                                                            AvatarCollisionTransformedContact9* out) {
    AvatarCollision_TransformContactPatch_801ECBB4(contactW, *M, *L, out);
}

// --- fn_801EA1A8: contact-record type dispatch + query output fields (0x801EB1EC .. 0x801EB4FC) ---
//
// Ground truth: `build/G2FE78/asm/auto_01_80182EF8_text.s` inside `fn_801EA1A8`.
//
// Once a candidate node is selected (`r9` after the `0x14`/`0x28` list walk at
// 0x801EB18C..0x801EB1CC), the solver copies a float/word from `0x28/0x2c(r26)` and loads the
// active **contact record** pointer from `0x2c(r26)` into `r4`. The classifier reads the
// 32-bit kind at `0x14(r4)` and dispatches:
//   * `0` — `.L_801EB214` — world/OBB-style patch: stores the kind in `0x4(r21)`, walks the
//     object at `r4+0x34`, and may set `materialResolveFlag` at `0x30(r21)` when the material
//     palette path (`lbl_803A85F4` / `lbl_8037CC98`) succeeds; otherwise clears the derived
//     vec3 slots on the stack and keeps a zero `0x30` with a flag byte in `r7`.
//   * `1` — `.L_801EB380` — material-query branch: compares masks built from `r4+0x7c` /
//     `r4+0x88` against scratch `r6`; on success copies `lhz/lbz` from `0x58/0x5a` of a
//     sub-object into the stack bundle that feeds locomotion; on failure writes `-1` /
//     `0xFF` into `surfaceMaterialId` / `surfaceMaterialAux` (`0x801EB41C`..`0x801EB434`).
//   * `4` — `.L_801EB4AC` — physics pair: stages two Vec3 pairs from `r4+0x64` and `r4+0x70`
//     into `0xb8..0xcc(r1)`, then forces `hitKindOrHandle = 0`, `surfaceMaterialId = -1`,
//     `surfaceMaterialAux = 0xFF` (`0x801EB4F0`..`0x801EB4F8`) before joining the common tail.
//
// The same `r21` field pattern appears in later duplicated slabs inside this function; treat
// this struct as the canonical layout for those writes when porting the full body to C.
//
// Offsets are relative to the pointer in `r21` for this phase (not necessarily `scratch` from
// the public `(ctx, scratch, …)` contract — that mapping is still being pinned down).

enum AvatarCollisionContactRecordType {
    AVATAR_COLLISION_CONTACT_TYPE_WORLD_PATCH = 0,
    AVATAR_COLLISION_CONTACT_TYPE_MATERIAL_QUERY = 1,
    AVATAR_COLLISION_CONTACT_TYPE_PHYSICS_PAIR = 4,
};

struct AvatarCollisionQueryHitClassifyOut {
    unsigned char unk00[4];
    unsigned int hitKindOrHandle; // +0x4
    unsigned char pad08[0x20 - 8];
    unsigned short surfaceMaterialId; // +0x20 — 0xFFFF (-1) when unknown / defaulted
    unsigned char surfaceMaterialAux; // +0x22 — often 0xFF when unset
    unsigned char pad23[0x30 - 0x23];
    unsigned int materialResolveFlag; // +0x30 — 1 after successful table resolve (type 0 path)
};

// Mirrors the constant stores at `.L_801EB4F0` (type `AVATAR_COLLISION_CONTACT_TYPE_PHYSICS_PAIR`).
extern "C" void AvatarCollision_QueryHitClassify_WriteType4Defaults(AvatarCollisionQueryHitClassifyOut* out) {
    out->hitKindOrHandle = 0;
    out->surfaceMaterialId = 0xFFFFU;
    out->surfaceMaterialAux = 0xFFU;
}

// --- fn_801EA1A8: three stack RAII objects (epilogue 0x801F0998..0x801F09B8) ---
//
// Ground truth: `build/G2FE78/asm/auto_01_80182EF8_text.s` — only one **`blr`** in the whole
// function (0x801F09E8), so every path reaches the same destructor trio before register restore.
//
// Destruction order is reverse of typical C++ member order: last-built auxiliary first, shape last.
// Each callee matches the collision_shapes pattern **`(this, r4=2)`** (base / non-delete dtor).
//
// | Stable name | `r1` offset | Dtor | Role |
// |---|---:|---|---|
// | `AvatarCollisionQueryHookupAux` | `+0x1A8` | **`fn_80183B80`** | First-slab-only hookup payload passed to **`fn_8021D378(..., sp+0x1a8)`** @ 0x801EAB30; initialized around 0x801EA8D4 (`addi r10,r1,0x1a8`, `stw r5,0x1a8(r1)`). |
// | `AvatarCollisionQueryMergedFlags` | `+0x188` | **`fn_8023DE2C`** | Long-lived query/scratch blob: **`addi r29,r1,0x188`** @ 0x801EA790; **`fn_8021D828`** takes `r7=sp+0x188` and `r8=*(uint32_t*)(sp+0x188)` @ 0x801EB010..0x801EB024. Holds merged SDA flag words (`lbl_80406FBC` / `lbl_80406FD0` / …) and related float slots touched across slabs. |
// | `AvatarCollisionQueryShape` | `+0xF8` | **`fn_8002E9AC`** | Transient **avatar collision shape**: base `r8=r1+0xf8` from 0x801EA1FC; **`gAvatarCollisionShapeVtable`** lands at **`sp+0x128` (= `this+0x30`)** and **`lbl_80344E68`** at **`sp+0x130` (= `this+0x38`)**; sub-fields cleared through `r8+0x24..0x44` during setup. Same destructor family as `docs/prd/collision_shapes.md`. |
//
// **Cleanup ownership:** only these three calls run teardown for the regions above; nothing earlier
// in `fn_801EA1A8` partially destroys them. Mid-function **`blrl`** sites are virtual calls on *other*
// objects (pool nodes, contact records), not these stack bases.
//
// **Not the same object:** classifier output for the `0x14` type dispatch is written through
// **`r21 = sp+0xb0`** (`AvatarCollisionQueryHitClassifyOut` notes above) — keep that separate from
// `+0x1A8` / `+0x188` / `+0xf8`.

enum AvatarCollisionQueryStackTempKind {
    AVATAR_COLLISION_QUERY_STACK_SHAPE = 0xF8,
    AVATAR_COLLISION_QUERY_STACK_MERGED_FLAGS = 0x188,
    AVATAR_COLLISION_QUERY_STACK_HOOKUP_AUX = 0x1A8,
};

// --- fn_801EA1A8: `lbl_80405750` global query root + 0x18-byte pool nodes (allocator / splice / unlink) ---
//
// `lbl_80405750` is a single word in .sdata holding a pointer to an **outer** record. The solver
// always uses `inner = (char*)root + 4` (asm `addi r9,r9,4` / `addic. r29,r28,4` after `lwz r28,
// lbl_80405750`). Naming matches `docs/prd/avatar_collision_query_solver.md` ("global scratch/list
// root"); overlap with `docs/prd/collision_shapes.md` is the repeated **r4 = 2 / r4 = 3** `blrl`
// teardown after doubly-linked unlink (same shape as OBB/sphere destructor subobject removal).
//
// **Entry patch — 0x801EA1D0 .. 0x801EA228** (`inner` = r9 after `root+4`):
//   `nested = *(inner + 0x30)`; read `tail = *(nested + 0xc)`, `next = *(nested + 0x10)`;
//   write `*(inner + 0xc) = tail`, `*(inner + 0x14) = *(inner + 0x8)`, `*(inner + 0x10) = next`.
//   This mirrors the mid-function **restore** at 0x801EAC78..0x801EACB4 (same fields), i.e. the
//   solver snapshots list head/tail from a nested blob for the query and puts it back before exit.
//
// **Bump slice from embedded pool — 0x801EAA58 .. 0x801EAAD0** (and every later copy of the same
// template, e.g. 0x801EAF54..0x801EAFBC): if `root != nullptr`, `cursor = *(inner+0xc)`,
// `limit = *(inner+0x14)`, `base = *(root+0x4)`. When `cursor + 0x18 <= limit`, a new node is carved
// from `base + cursor`, `*(inner+0x10)` / `*(inner+0xc)` are advanced, and links at `node+0x4/0x8/0xc`
// are wired like a list splice. Otherwise the node pointer is cleared and the path falls through to
// **`fn_801BB8D8(0x18)`** (0x801EAAF4..0x801EAB0C) — the same 24-byte allocator described in the PRD.
//
// **Node header (0x18 bytes)** after allocation:
//   `*(node+0x0) = inner`, `*(node+0x10) = &lbl_80344E50` (vtable-like), `*(node+0x14) = inner`.
//
// **Splice helpers** (register args are the PPC values at the `bl`):
//   * First query slab only: **`fn_8021D378`** at **0x801EAB30** — `(r3,r4,r5,r6) = (root, node,
//     inner, sp+0x1a8)`.
//   * All following slabs inside this function: **`fn_8021D828`** starting at **0x801EB028** —
//     `(r3..r8) = (root, node, inner, sp+0xf8, sp+0x188, *(sp+0x188))` per the setup at 0x801EB010..
//     0x801EB024 (r8 is `lwz r8,0x188(r1)`).
//
// **Failure / teardown — same pattern as collision_shapes destructors** (see 0x801EAB34..0x801EABFC
// and 0x801EB02C..0x801EB0F4): if `*(node+0x14) == 0`, unlink the `0x0/0x4/0x8/0xc` list using the
// owner at `*(node+0x0)`, then **`blrl` with r4 = 2** when `*(node+0x0) != 0`, else **r4 = 3** on the
// `+0x10` dispatch table (offset in `lha 0x8`, fn ptr in `lwz 0xc` — identical recipe to
// `fn_801816FC` / `fn_80181AE4` in the collision-shape PRD).

// Word-sized SDA pointer (address of the outer query-root object).
extern int lbl_80405750;

extern "C" {
// Returns an aligned pointer; size is always 0x18 for this cluster’s list nodes.
void* fn_801BB8D8(unsigned int byteSize);

// Longer hookup helper used for the first collision-query slab in `fn_801EA1A8` only.
void fn_8021D378(void* queryRoot, void* node18, void* queryInnerAtRootPlus4, void* stack_1a8);

// Compact hookup helper used for every repeated allocate/splice block after 0x801EB010.
void fn_8021D828(void* queryRoot, void* node18, void* queryInnerAtRootPlus4, void* stack_f8,
                 void* stack_188, void* extra_r8);

// Stack RAII epilogue targets (`r4` is always `2` in `fn_801EA1A8`).
void fn_80183B80(void* avatarCollisionQueryHookupAux_atR1_1A8, int destroyFlags);
void fn_8023DE2C(void* avatarCollisionQueryMergedFlags_atR1_188, int destroyFlags);
void fn_8002E9AC(void* avatarCollisionQueryShape_atR1_F8, int destroyFlags);
}

// Layout documentation only — not yet wired into a full C port of `fn_801EA1A8`.
struct AvatarCollisionQueryInner {
    unsigned char pad00[8];
    unsigned int field08;     // +0x8 — copied to +0x14 during entry patch
    unsigned int bumpCursor;  // +0xc — byte offset into pool at *(outer+0x4)
    unsigned int field10;     // +0x10 — list / freelist handoff in bump path
    unsigned int bumpEnd;     // +0x14 — first byte past embedded pool slab
    unsigned char pad18[0x30 - 0x18];
    void* nested30; // +0x30 — source of tail/next for entry/exit list patch
};

#endif /* TAK_TEXT_801EA1A8_CPP_INCLUDED */
