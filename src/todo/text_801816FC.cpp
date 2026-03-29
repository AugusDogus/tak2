// RE target scaffold for the top-priority unnamed text cluster.
//
// Address range: 0x801816FC..0x80182EF8
//
// Early observations from build/G2FE78/asm/todo/text_801816FC.s:
// - fn_801816FC (OBB) and fn_80181AE4 (sphere): same machine code apart from PC-relative
//   branch/bl offsets; both install gAvatarCollisionShapeVtable at +0x30 and optionally
//   fn_801BB9E0(this) when flags & 1. Both destructors are decompiled as separate symbols.
// - AvatarCollisionObb_GetBounds and AvatarCollisionSphere_GetBounds compute AABB-like
//   extents for OBB and sphere data respectively.
// - The tiny helpers at 0x80181DB4..0x80181DE0 are not collision-specific; callers in
//   save/menu code use them as a generic three-slot selector state block.
// - Constructor and string tracing now tie 0x80181E00..0x80181F2C to the unlockables
//   menu path: one entry/item object, a menu-state object, and the larger screen object.
// - The later branch at 0x80182028 resolves into the audio settings screen path, so this
//   unit is a mix of collision, frontend selector helpers, unlockables UI, and options UI.
// - 0x80182134/0x80182154 are now bounded as the small memory-card problem dialog family:
//   wrong-device, no-card, corrupted-card, damaged-card, and missing-save prompts all
//   route through the same state-driven initializer at 0x80046824.
// - 0x801820DC/0x801821A8 are the sibling file-op screen family used for delete/format
//   and broader memory-card management flows rather than the single warning dialog.
// - Constructor-side tracing now pins the corresponding vtables as
//   gMemoryCardProblemDialogVtable (0x80370C60), gMemoryCardFileOpScreenVtable
//   (0x80371128), and shared gMemoryCardScreenBaseVtable (0x803715E8).
// - The unresolved 0x8003CA9C/0x80043BDC/0x80043D10 owner chain is now at least bounded
//   semantically: branch 0x80053444 builds a chooser over startup-logo ids
//   ("thq", "nick", "avlogo", "BinkLogo") before instantiating the 0x3914-sized screen.
// - FrontendState34_SetWidgetEnabled (0x801821C8): enables/disables the widget at +0x4E2C
//   via fn_802D3DB4 / fn_802D3E30 when the gate pointer at +0x810C is non-null for the
//   "on" path; mirrors 0/1 into +0x6B10 (mirror is 1 only when enabled && gate != 0).
// - The separate 0x8036EB30 family is still intentionally named conservatively as
//   gFrontendState34Vtable: constructor 0x800586EC only proves that it is allocated
//   when global frontend state 0x34 is active, with child widgets at +0x14F0/+0x168C.
//   Its first local behavior/helper is now FrontendState34_SetWidgetEnabled and its
//   local destructor is FrontendState34_Destroy.
// - 0x80182290 tears down a tiny shared object family with vtable 0x8037F4F8 that also
//   appears in the generic engine code around 0x802165EC; its semantic type is still open.
// - UiObject8036EAB8_Destroy .. UiObject8036EA28Leaf_Destroy: same pattern as E9B0
//   (lbl_80345390 at +0xC, fn_801BB9E0 when flags & 1).
// - UiObject8036EA28_Destroy: installs lbl_8036EA28 at +0x144, lbl_8036E9E8 at +0xC,
//   calls fn_801CA458(this+0x12C, 0), then base lbl_80345390 + optional free.
// - UiObject8036E9B0_Destroy .. UiObject8036E860_Destroy: base vtable lbl_80345390 at
//   +0xC, conditional fn_801BB9E0 when (flags & 1) (see below).

// MWCC has no C99 fabsf; match PPC fabs semantics for normals via bit-clear.
static inline float TakAbsF32(float x) {
    union {
        float f;
        unsigned int u;
    } v;
    v.f = x;
    v.u &= 0x7fffffffU;
    return v.f;
}

// --- Frontend UI: trivial destructors 0x80182304..0x801823A0 (lbl_80345390 + optional free) ---
extern char lbl_80345390;
extern char lbl_8037F4F8;
extern int lbl_80405730;
extern void fn_801BB9E0(void* p);
extern void fn_801CA458(void* p, int flags);
extern void fn_802D6D6C(void* p, int flags);
extern char lbl_8036EA28;
extern char lbl_8036E9E8;

extern void fn_802D2124(void* p, int flags);
extern void fn_802D3DB4(void* p);
extern void fn_802D3E30(void* p);
extern void fn_8005F980(void* p, int flags);
extern void fn_80043D10(void* p, int flags);
extern void fn_802CE3F8(void* p, int flags);
extern void fn_8004C938(void* p, int flags);
extern void fn_8004A2DC(void* p, int flags);
extern void fn_8003D790(void* p, int flags);
extern void fn_802D96D0(void* p, int flags);

extern "C" {
// PRD collision_shapes: sphere bounds scale (2.0f in .sdata2)
extern float lbl_80406F90;

// Shared base vtable installed at this+0x30 during avatar shape teardown (rodata 0x8037FC10).
extern char gAvatarCollisionShapeVtable[];

// AvatarCollisionObb layout (from asm for 0x801816FC / 0x80181914 and PRD collision_shapes):
//   +0x20  void*   rotation rows (3x3 column data; GetBounds loads via ptr at obbBase+0x20)
//   +0x30  void**  vtable (shared gAvatarCollisionShapeVtable on teardown)
//   +0x40  embedded list node / subobject — 16-byte header + descriptor at +0x10 (vtable-style
//          dispatch: s16 offset at desc+8, fn ptr at desc+0xC; called with r4=2 or 3)
//   +0x44  int     guard — non-zero enables +0x40 path in destructor
//   +0x48  doubly-linked list node { head ptr, next, prev, ... } embedded in the OBB object
//   +0x5C  start of OBB geometry block used by GetBounds (3x3 rotation storage + center ptr pair)
//   +0x6C  float[3] half-extents (ex, ey, ez) as bit-copied words; center follows in same block
//
// fn_801816FC: Avatar collision OBB destructor (0x801816FC, size 0x218). Same control flow as
// fn_80181AE4; separate symbol so PC-relative branches (e.g. bl fn_801BB9E0) match the DOL.
#pragma dont_inline on
void fn_801816FC(void* self, int flags) {
    char* const thisPtr = (char*)self;
    *(void**)(thisPtr + 0x30) = (void*)&gAvatarCollisionShapeVtable;

    if (*(int*)(thisPtr + 0x44)) {
        char* slot40 = *(char**)(thisPtr + 0x40);
        if (slot40) {
            if (*(void**)slot40) {
                void** desc = *(void***)(slot40 + 0x10);
                short dOff = *(short*)((char*)desc + 8);
                void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xc));
                vfn(slot40 + dOff, 2);

                char* headBase = *(char**)slot40;
                int kNode = *(int*)(slot40 + 0xc);
                int kHead = *(int*)(headBase + 0xc);
                if (kNode == kHead) {
                    int nxt = *(int*)(slot40 + 4);
                    *(int*)(headBase + 0x10) = nxt;
                    if (nxt == -1) {
                        *(int*)(headBase + 0xc) = 0;
                    } else {
                        char* arr = *(char**)headBase;
                        char* sl = arr + nxt;
                        int lk = *(int*)(sl + 0xc);
                        *(int*)(headBase + 0xc) = lk;
                        *(int*)(sl + 8) = lk;
                    }
                } else {
                    char* arr = *(char**)headBase;
                    int off8 = *(int*)(slot40 + 8);
                    int idx = *(int*)(slot40 + 4);
                    char* sl = arr + off8;
                    *(int*)(sl + 4) = idx;
                    idx = *(int*)(slot40 + 4);
                    if (idx != -1) {
                        arr = *(char**)headBase;
                        off8 = *(int*)(slot40 + 8);
                        sl = arr + idx;
                        *(int*)(sl + 8) = off8;
                    }
                }
            } else {
                void** desc = *(void***)(slot40 + 0x10);
                short dOff = *(short*)((char*)desc + 8);
                void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xc));
                vfn(slot40 + dOff, 3);
            }
        }
    }

    char* outer = *(char**)(thisPtr + 0x48);
    char* const node48 = thisPtr + 0x48;
    if (outer) {
        char* inner = *(char**)outer;
        if (*(void**)(inner + 0x30) == (void*)node48) {
            int v = *(int*)(node48 + 4);
            *(int*)(inner + 0x30) = v;
        }
        char* p = *(char**)(node48 + 4);
        int q = *(int*)(node48 + 8);
        *(int*)(p + 8) = q;
        p = *(char**)(node48 + 8);
        if (p) {
            q = *(int*)(node48 + 4);
            *(int*)(p + 4) = q;
        }

        char* link = *(char**)(thisPtr + 0x48);
        void** desc = *(void***)(link + 0x10);
        short dOff = *(short*)((char*)desc + 8);
        void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xc));
        vfn(link + dOff, 2);

        char* headBase = *(char**)(thisPtr + 0x48);
        int kInner = *(int*)(inner + 0xc);
        int kHead = *(int*)(headBase + 0xc);
        if (kHead == kInner) {
            int nxt = *(int*)(headBase + 4);
            *(int*)(inner + 0x10) = nxt;
            if (nxt == -1) {
                *(int*)(inner + 0xc) = 0;
            } else {
                char* arr = *(char**)inner;
                char* sl = arr + nxt;
                int lk = *(int*)(sl + 0xc);
                *(int*)(inner + 0xc) = lk;
                *(int*)(sl + 8) = lk;
            }
        } else {
            char* arr = *(char**)inner;
            int off8 = *(int*)(headBase + 8);
            int idx = *(int*)(headBase + 4);
            char* sl = arr + off8;
            *(int*)(sl + 4) = idx;
            idx = *(int*)(headBase + 4);
            if (idx != -1) {
                arr = *(char**)inner;
                off8 = *(int*)(headBase + 8);
                sl = arr + idx;
                *(int*)(sl + 8) = off8;
            }
        }

        *(int*)(node48 + 0x10) = -1;
        *(int*)(node48 + 0xc) = 0;
        *(int*)node48 = 0;
        *(int*)(node48 + 4) = 0;
        *(int*)(node48 + 8) = 0;
    }

    if (flags & 1) {
        fn_801BB9E0(thisPtr);
    }
}
#pragma dont_inline off

// fn_80181AE4: Avatar collision sphere destructor (0x80181AE4, size 0x218).
// Same logic as fn_801816FC; second emitted instance for sphere vtable slot (different bl offsets).
#pragma dont_inline on
void fn_80181AE4(void* self, int flags) {
    char* const thisPtr = (char*)self;
    *(void**)(thisPtr + 0x30) = (void*)&gAvatarCollisionShapeVtable;

    if (*(int*)(thisPtr + 0x44)) {
        char* slot40 = *(char**)(thisPtr + 0x40);
        if (slot40) {
            if (*(void**)slot40) {
                void** desc = *(void***)(slot40 + 0x10);
                short dOff = *(short*)((char*)desc + 8);
                void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xc));
                vfn(slot40 + dOff, 2);

                char* headBase = *(char**)slot40;
                int kNode = *(int*)(slot40 + 0xc);
                int kHead = *(int*)(headBase + 0xc);
                if (kNode == kHead) {
                    int nxt = *(int*)(slot40 + 4);
                    *(int*)(headBase + 0x10) = nxt;
                    if (nxt == -1) {
                        *(int*)(headBase + 0xc) = 0;
                    } else {
                        char* arr = *(char**)headBase;
                        char* sl = arr + nxt;
                        int lk = *(int*)(sl + 0xc);
                        *(int*)(headBase + 0xc) = lk;
                        *(int*)(sl + 8) = lk;
                    }
                } else {
                    char* arr = *(char**)headBase;
                    int off8 = *(int*)(slot40 + 8);
                    int idx = *(int*)(slot40 + 4);
                    char* sl = arr + off8;
                    *(int*)(sl + 4) = idx;
                    idx = *(int*)(slot40 + 4);
                    if (idx != -1) {
                        arr = *(char**)headBase;
                        off8 = *(int*)(slot40 + 8);
                        sl = arr + idx;
                        *(int*)(sl + 8) = off8;
                    }
                }
            } else {
                void** desc = *(void***)(slot40 + 0x10);
                short dOff = *(short*)((char*)desc + 8);
                void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xc));
                vfn(slot40 + dOff, 3);
            }
        }
    }

    char* outer = *(char**)(thisPtr + 0x48);
    char* const node48 = thisPtr + 0x48;
    if (outer) {
        char* inner = *(char**)outer;
        if (*(void**)(inner + 0x30) == (void*)node48) {
            int v = *(int*)(node48 + 4);
            *(int*)(inner + 0x30) = v;
        }
        char* p = *(char**)(node48 + 4);
        int q = *(int*)(node48 + 8);
        *(int*)(p + 8) = q;
        p = *(char**)(node48 + 8);
        if (p) {
            q = *(int*)(node48 + 4);
            *(int*)(p + 4) = q;
        }

        char* link = *(char**)(thisPtr + 0x48);
        void** desc = *(void***)(link + 0x10);
        short dOff = *(short*)((char*)desc + 8);
        void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xc));
        vfn(link + dOff, 2);

        char* headBase = *(char**)(thisPtr + 0x48);
        int kInner = *(int*)(inner + 0xc);
        int kHead = *(int*)(headBase + 0xc);
        if (kHead == kInner) {
            int nxt = *(int*)(headBase + 4);
            *(int*)(inner + 0x10) = nxt;
            if (nxt == -1) {
                *(int*)(inner + 0xc) = 0;
            } else {
                char* arr = *(char**)inner;
                char* sl = arr + nxt;
                int lk = *(int*)(sl + 0xc);
                *(int*)(inner + 0xc) = lk;
                *(int*)(sl + 8) = lk;
            }
        } else {
            char* arr = *(char**)inner;
            int off8 = *(int*)(headBase + 8);
            int idx = *(int*)(headBase + 4);
            char* sl = arr + off8;
            *(int*)(sl + 4) = idx;
            idx = *(int*)(headBase + 4);
            if (idx != -1) {
                arr = *(char**)inner;
                off8 = *(int*)(headBase + 8);
                sl = arr + idx;
                *(int*)(sl + 8) = off8;
            }
        }

        *(int*)(node48 + 0x10) = -1;
        *(int*)(node48 + 0xc) = 0;
        *(int*)node48 = 0;
        *(int*)(node48 + 4) = 0;
        *(int*)(node48 + 8) = 0;
    }

    if (flags & 1) {
        fn_801BB9E0(thisPtr);
    }
}
#pragma dont_inline off

// AvatarCollisionObb_GetBounds (0x80181914): axis-aligned bounds for an avatar OBB.
//
// Output `Bounds` layout (matches asm stores; differs from AvatarCollisionSphere_GetBounds):
//   +0x00  int   type - always 0 for OBB (stw r0,0(r4) with r0 cleared).
//   +0x04  float min along world axis 0
//   +0x08  float min along world axis 1
//   +0x0C  float max along world axis 0
//   +0x10  float max along world axis 1
// (Only two projected axes are written; no +0x14/+0x18 min/max pair in this function.)
//
// Object layout (from asm):
//   this+0x6C..+0x74  float OBB half-extents (ex, ey, ez), loaded via lwz bit patterns.
//   this+0x7C         float* M - 3x3 rotation (column-major); row 0 uses M[0],M[3],M[6];
//                     row 1 uses *(M+8), *(M+0x14), *(M+0x20).
//   this+0x80         void*  center - vec3; axis0 uses *(float*)center, axis1 uses *(float*)(center+8).
//
// For each axis: half = sum_i |R_row_i| * e_i; min = c - half, max = c + half.
// Original TU also loads lbl_803737A0 (0.0f) into many stack slots; omitted here - same numerics.
#pragma dont_inline on
int AvatarCollisionObb_GetBounds(void* self, void* outBounds) {
    typedef union {
        float f;
        int i;
    } FloatInt;

    char* const thisPtr = (char*)self;
    char* const out = (char*)outBounds;
    char* const obbBase = thisPtr + 0x5C;
    char* const extentWords = thisPtr + 0x6C;

    float* const rotM = *(float**)(obbBase + 0x20);
    void* const centerObj = *(void**)(obbBase + 0x24);

    *(int*)out = 0;

    FloatInt ex;
    FloatInt ey;
    FloatInt ez;
    ex.i = *(int*)(extentWords + 0);
    ey.i = *(int*)(extentWords + 4);
    ez.i = *(int*)(extentWords + 8);

    float m00 = rotM[0];
    float m01 = rotM[3];
    float m02 = rotM[6];
    float half0 =
        TakAbsF32(m00) * ex.f + TakAbsF32(m01) * ey.f + TakAbsF32(m02) * ez.f;

    float c0 = *(float*)centerObj;
    *(float*)(out + 0x04) = c0 - half0;
    *(float*)(out + 0x0C) = c0 + half0;

    // Second row: lfs at +8, +0x14, +0x20 then fmuls |.| with ex, ey, ez in that order.
    float r1a = *(float*)((char*)rotM + 8);
    float r1b = *(float*)((char*)rotM + 0x14);
    float r1c = *(float*)((char*)rotM + 0x20);
    float half1 =
        TakAbsF32(r1a) * ex.f + TakAbsF32(r1b) * ey.f + TakAbsF32(r1c) * ez.f;

    float c1 = *(float*)((char*)centerObj + 8);
    *(float*)(out + 0x08) = c1 - half1;
    *(float*)(out + 0x10) = c1 + half1;

    return 1;
}
#pragma dont_inline off

// AvatarCollisionSphere_GetBounds (0x80181CFC): writes bounds type 2, min/max vec3 at +0x2C/+0x38.
// Center at this+0x60, radius at this+0x6C; effective extent = radius * lbl_80406F90.
// Spills via stack + int bit-copies match the DOL stfs/lwz/stw sequence for objdiff.
#pragma dont_inline on
int AvatarCollisionSphere_GetBounds(void* self, void* outBounds) {
    typedef union {
        float f;
        int i;
    } FloatInt;

    char* const thisPtr = (char*)self;
    char* const out = (char*)outBounds;
    char* const center = thisPtr + 0x60;
    char* const minBase = out + 0x2C;
    char* const maxBase = out + 0x38;

    *(int*)out = 2;

    const float scale = lbl_80406F90;
    float extent = *(float*)(thisPtr + 0x6C) * scale;
    float cx = *(float*)(thisPtr + 0x60);
    float cy = *(float*)(center + 4);
    float cz = *(float*)(center + 8);

    FloatInt spill[3];
    spill[0].f = cx - extent;
    spill[1].f = cy - extent;
    spill[2].f = cz - extent;
    *(int*)(out + 0x2C) = spill[0].i;
    *(int*)(minBase + 8) = spill[2].i;
    *(int*)(minBase + 4) = spill[1].i;

    cx = *(float*)(thisPtr + 0x60);
    cy = *(float*)(center + 4);
    cz = *(float*)(center + 8);
    spill[0].f = cx + extent;
    spill[1].f = cy + extent;
    spill[2].f = cz + extent;
    *(int*)(out + 0x38) = spill[0].i;
    *(int*)(maxBase + 4) = spill[1].i;
    *(int*)(maxBase + 8) = spill[2].i;

    return 1;
}
#pragma dont_inline off

// PRD collision_shapes: string id for avatar OBB collision (rodata 0x8034B930)
extern const char gAvatarCollisionObbName[];

const char* AvatarCollisionObb_GetName(void) {
    return gAvatarCollisionObbName;
}

// PRD collision_shapes: string id for avatar sphere collision (rodata 0x8034B934)
extern const char gAvatarCollisionSphereName[];

const char* AvatarCollisionSphere_GetName(void) {
    return gAvatarCollisionSphereName;
}

// ThreeSlotSelector: trivial state setters (+0x5C hasSelection, +0x60 int[3] slotEnabled)
void ThreeSlotSelector_SetHasSelection(void* self, int value) {
    *(int*)((char*)self + 0x5C) = value;
}

#pragma dont_inline on
void ThreeSlotSelector_SetSlotEnabled(void* self, int slot, int enabled) {
    slot <<= 2;
    self = (char*)self + 0x60;
    *(int*)((char*)self + slot) = enabled;
}
#pragma dont_inline off

void ThreeSlotSelector_EnableSlot(void* self, int slot) {
    ThreeSlotSelector_SetSlotEnabled(self, slot, 1);
}

// fn_80181DF0 / fn_80181DF8: lwz/stw on sda21 lbl_80404EE0 (word in .sdata)
extern int lbl_80404EE0;

int fn_80181DF0(void) {
    return lbl_80404EE0;
}

void fn_80181DF8(void*, int value) {
    lbl_80404EE0 = value;
}

// --- Unlockables menu: 0x540-byte row type + state/screen layouts ---
//
// UnlockablesMenuItem (>= 0x9FC bytes from GetUserData at +0x9F8; destructor order):
//   +0x19C  nested sub-object — fn_802D6D6C(..., 2)
//   +0x388  nested sub-object — fn_802D2124(..., 2)
//   +0x524  nested sub-object — fn_802D2124(..., 2)
//   +0x6C0  nested sub-object — fn_802D2124(..., 2)
//   +0x85C  nested sub-object — fn_802D2124(..., 2)
//   +0x9F8  void* user data pointer (see UnlockablesMenuItem_GetUserData)
// Base: fn_802D2124(this, flags) after nested teardown (matches other frontend UI dtors).
//
// UnlockablesMenuRow (0x540 bytes per slot, from destructor iteration):
//   +0x198  void** vtable — dtor uses *(s16*)(vt+8) as byte offset from row base and
//           *(void**)(vt+0xC) as the function pointer; called as fn(row + offset, 0).
// Reverse walk: pointer starts at (parent + 0x4254); each step subtracts 0x540 until the
// cursor equals (parent + 0x354). Same pattern as AudioSettingsScreen_Destroy.
//
// UnlockablesMenuState layout (offsets from destructor):
//   +0x10        sub-object — fn_8003D790(..., 2)
//   +0x1B8       sub-object — fn_802D2124(..., 2)
//   +0x354..+0x4254  exclusive upper at +0x4254: array of 0x540-byte rows (vtable at +0x198)
//   +0x4258      backing storage — fn_8004A2DC(..., 2)
//   +0x20000-0x1BC0 (+0x1E440)  dynamic chunk — fn_8004C938(..., 2)
// Base teardown: fn_802D96D0(this, flags).
//
// UnlockablesMenuScreen: same +0x354..+0x4254 row sweep and same +0x1E440 / +0x4258 / +0x1B8 / +0x10
// sequence, plus six extra sub-objects under (this + 0x30000): +0x44E4, +0x4680, +0x481C, +0x49B8,
// +0x4B54, +0x4CF0 — each fn_802D2124(..., 2) before the shared array teardown.

void UnlockablesMenuItem_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    fn_802D2124(obj + 0x85C, 2);
    fn_802D2124(obj + 0x6C0, 2);
    fn_802D2124(obj + 0x524, 2);
    fn_802D2124(obj + 0x388, 2);
    fn_802D6D6C(obj + 0x19C, 2);
    fn_802D2124(self, flags);
}

void* UnlockablesMenuItem_GetUserData(void* self) {
    return *(void**)((char*)self + 0x9F8);
}

void UnlockablesMenuState_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    fn_8004C938(obj + (0x2 << 16) - 0x1bc0, 2);
    fn_8004A2DC(obj + 0x4258, 2);
    char* const low = obj + 0x354;
    if ((unsigned int)low == 0U) {
        goto after_rows;
    }
    char* cur = obj + 0x4254;
    if (low == cur) {
        goto after_rows;
    }
    char* const limit = low;
    for (;;) {
        cur -= 0x540;
        void** vt = *(void***)(cur + 0x198);
        short voff = *(short*)((char*)vt + 8);
        void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)vt + 0xC));
        vfn(cur + voff, 0);
        if (limit == cur) {
            break;
        }
    }
after_rows:
    fn_802D2124(obj + 0x1B8, 2);
    fn_8003D790(obj + 0x10, 2);
    fn_802D96D0(self, flags);
}

void UnlockablesMenuScreen_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    char* const w3 = obj + (0x3 << 16);
    fn_802D2124(w3 + 0x4cf0, 2);
    fn_802D2124(w3 + 0x4b54, 2);
    fn_802D2124(w3 + 0x49b8, 2);
    fn_802D2124(w3 + 0x481c, 2);
    fn_802D2124(w3 + 0x4680, 2);
    fn_802D2124(w3 + 0x44e4, 2);
    fn_8004C938(obj + (0x2 << 16) - 0x1bc0, 2);
    fn_8004A2DC(obj + 0x4258, 2);
    char* const low = obj + 0x354;
    if ((unsigned int)low == 0U) {
        goto after_rows;
    }
    char* cur = obj + 0x4254;
    if (low == cur) {
        goto after_rows;
    }
    char* const limit = low;
    for (;;) {
        cur -= 0x540;
        void** vt = *(void***)(cur + 0x198);
        short voff = *(short*)((char*)vt + 8);
        void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)vt + 0xC));
        vfn(cur + voff, 0);
        if (limit == cur) {
            break;
        }
    }
after_rows:
    fn_802D2124(obj + 0x1B8, 2);
    fn_8003D790(obj + 0x10, 2);
    fn_802D96D0(self, flags);
}

// --- AudioSettingsScreen (0x80182028): 0x540-byte menu item array + subobject teardown ---
//
// Layout (offsets referenced by AudioSettingsScreen_Destroy):
//   +0x204AC .. +0x243AC  Twelve 0x540-byte slots (exclusive upper at +0x243AC). Each slot has a
//                         vtable pointer at +0x198; dtor is dispatched via *(s16*)(vt+8) offset
//                         and *(void**)(vt+0xC) with r4 = 0 (same pattern as Unlockables menus).
//   +0x20310              Sub-object - fn_802D2124(..., 2)
//   +0x15804              Sub-object - fn_802CE3F8(..., 2)  (this + 0x10000 + 0x5804)
//   +0xACF8               Sub-object - fn_802CE3F8(..., 2)  (this + 0x10000 - 0x5308)
//   +0xAB0C               Sub-object - fn_802D6D6C(..., 2) (this + 0x10000 - 0x54F4)
// Final: fn_802CE3F8(this, flags) with caller destructor flags (not constant 2).

void AudioSettingsScreen_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    char* const w2 = obj + (0x2 << 16);
    char* const low = w2 + 0x4AC;
    // ASM: addic. on (this+0x20000)+0x4AC - skip loop if low 32 bits of sum are 0
    if ((unsigned int)low == 0) {
        goto after_items;
    }
    char* cur = w2 + 0x43AC;
    if (low == cur) {
        goto after_items;
    }
    for (;;) {
        cur -= 0x540;
        void** vt = *(void***)(cur + 0x198);
        short voff = *(short*)((char*)vt + 8);
        void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)vt + 0xC));
        vfn(cur + voff, 0);
        if (low == cur) {
            break;
        }
    }
after_items:
    fn_802D2124(obj + 0x20310, 2);
    char* const w1 = obj + (0x1 << 16);
    fn_802CE3F8(w1 + 0x5804, 2);
    fn_802CE3F8(w1 - 0x5308, 2);
    fn_802D6D6C(w1 - 0x54F4, 2);
    fn_802CE3F8(self, flags);
}

// --- Memory card problem dialog (vtable gMemoryCardProblemDialogVtable @ 0x80370C60) ---

// MemoryCardProblemDialog_Destroy (0x80182134): forwards to fn_80043D10 (base teardown / free path).
void MemoryCardProblemDialog_Destroy(void* self, int flags) {
    fn_80043D10(self, flags);
}

// MemoryCardProblemDialog_DestroyImpl (0x80182154): subobject teardown then fn_80043D10.
// ASM: addis r29,r30,0x4 then addi r3,r29,0x6804 and addi r3,r29,0x6668 (reuse high base).
void MemoryCardProblemDialog_DestroyImpl(void* self, int flags) {
    char* obj = (char*)self;
    char* base = obj + 0x40000;
    fn_802D6D6C(base + 0x6804, 2);
    fn_802D2124(base + 0x6668, 2);
    fn_80043D10(self, flags);
}

// MemoryCardFileOpScreen_Destroy (0x801820DC): ASM uses addis/addi pairs (not one large offset) before each fn_802CE3F8(..., 2).
void MemoryCardFileOpScreen_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    char* p1 = obj + (5 << 16);
    fn_802CE3F8(p1 + 0x1174, 2);
    char* p2 = obj + (4 << 16);
    fn_802CE3F8(p2 + 0x6668, 2);
    fn_80043D10(self, flags);
}

// MemoryCardFileOpScreen_DestroyImpl (0x801821A8): single bl to fn_802CE3F8 with (this, flags) unchanged from entry.
void MemoryCardFileOpScreen_DestroyImpl(void* self, int flags) {
    fn_802CE3F8(self, flags);
}

// --- FrontendState34 (vtable gFrontendState34Vtable @ 0x8036EB30): partial layout ---
// Offsets referenced by FrontendState34_SetWidgetEnabled / FrontendState34_Destroy:
//   +0x14F0  sub-object — fn_802D2124(..., 2) in Destroy
//   +0x168C  sub-object — fn_802D6D6C(..., 2) in Destroy
//   +0x4E2C  widget — enable/disable helpers fn_802D3DB4 / fn_802D3E30
//   +0x6B10  int — cached enabled mirror (0 or 1)
//   +0x810C  void* — gate; both the enable path and +0x6B10=1 require this != NULL

// FrontendState34_SetWidgetEnabled (0x801821C8)
void FrontendState34_SetWidgetEnabled(void* self, int enabled) {
    char* obj = (char*)self;
    void* gate = *(void**)(obj + 0x810C);
    if (enabled && gate) {
        fn_802D3DB4(obj + 0x4E2C);
    } else {
        fn_802D3E30(obj + 0x4E2C);
    }
    int mirror = (enabled && gate) ? 1 : 0;
    *(int*)(obj + 0x6B10) = mirror;
}

// FrontendState34_Destroy (0x80182240)
void FrontendState34_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    fn_802D6D6C(obj + 0x168C, 2);
    fn_802D2124(obj + 0x14F0, 2);
    fn_8005F980(obj, flags);
}

// UiObject8037F4F8_Destroy (0x80182290): vtable 0x8037F4F8; clear SDA lbl_80405730;
// teardown subobjects at +0x21C and +0x30 via fn_802D6D6C(..., 2); base vtable + optional free.
void UiObject8037F4F8_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    *(void**)(obj + 0xC) = (void*)&lbl_8037F4F8;
    lbl_80405730 = 0;
    fn_802D6D6C(obj + 0x21C, 2);
    fn_802D6D6C(obj + 0x30, 2);
    *(void**)(obj + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(obj);
    }
}

void UiObject8036EAB8_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036EA80_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036EA28Leaf_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036EA28_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    *(void**)(obj + 0x144) = (void*)&lbl_8036EA28;
    *(void**)(obj + 0xC) = (void*)&lbl_8036E9E8;
    fn_801CA458(obj + 0x12C, 0);
    *(void**)(obj + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(obj);
    }
}

// --- Frontend UI: trivial destructors 0x8018240C..0x80182510 (lbl_80345390 + optional free) ---
void UiObject8036E9B0_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036E940_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036E908_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036E8D0_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036E898_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}

void UiObject8036E860_Destroy(void* self, int flags) {
    *(void**)((char*)self + 0xC) = (void*)&lbl_80345390;
    if (flags & 1) {
        fn_801BB9E0(self);
    }
}
}  // extern "C"

// fn_80182C60: vtable thunk dispatching slot at 0x78/0x7C on this->vtable (+0x190).
// Slot 0x78 holds a signed halfword offset from (this+0x190), slot 0x7C holds the function ptr.
// No extra args forwarded; callee receives only the adjusted this pointer.
// Vtable slot: 0x78 (offset 0x78 from vtable base)
void fn_80182C60(void* self) {
    void** vtable = *(void***)((char*)self + 0x190);
    short offset = *(short*)((char*)vtable + 0x78);
    void (*fn)(void*) = (void (*)(void*))(*(void**)((char*)vtable + 0x7C));
    fn((void*)((char*)self + 0x190 + offset));
}

// fn_80182CAC: vtable thunk dispatching slot at 0x128/0x12C on this->vtable (+0x30).
// Slot 0x128 holds a signed halfword offset from this, slot 0x12C holds the function ptr.
// No extra args forwarded; callee receives only the adjusted this pointer.
// Vtable slot: 0x128 (offset 0x128 from vtable base)
void fn_80182CAC(void* self) {
    void** vtable = *(void***)((char*)self + 0x30);
    short offset = *(short*)((char*)vtable + 0x128);
    void (*fn)(void*) = (void (*)(void*))(*(void**)((char*)vtable + 0x12C));
    fn((void*)((char*)self + offset));
}

// --- Frontend UI vtable stubs / slot fns (0x80182544..0x801825CC) ---
// Vtable / rodata placements (auto_03_80344B40_rodata.s):
//   fn_80182544: lbl_8036B148+0x14; lbl_8036E748/768/788/7A8/7E8+0x14
//   fn_80182548: lbl_8036E7C8+0x14
//   fn_80182564: lbl_8036E688+0x2C
//   fn_80182574: address taken at 0x80115060 (callback / indirection; not a .4byte vtable cell in rodata)
//   fn_801825B0: lbl_8036B3A0+0x4C
//   fn_801825B4: lbl_8036E398+0x2C
//   fn_801825B8: lbl_8036E398+0x34
//   fn_801825BC: lbl_80363208 (0xFFFF + fn halfword/dispatch pair)
//   fn_801825C8: lbl_8036E1F8+0x2C
//   fn_801825CC: lbl_8036E1F8+0x34

// Vtable slot: +0x14 (and siblings) — blr stub
void fn_80182544(void*) {}

// Vtable slot: +0x14 — init three floats at +0x14..+0x1C from lbl_803737B0
extern float lbl_803737B0;
void fn_80182548(void* self) {
    float v = lbl_803737B0;
    char* p = (char*)self;
    *(float*)(p + 0x14) = v;
    *(float*)(p + 0x1C) = v;
    *(float*)(p + 0x18) = v;
}

// Vtable slot: +0x2C — return this + index*0x38 + 0x26A8
void* fn_80182564(void* self, int idx) {
    return (char*)self + idx * 0x38 + 0x26A8;
}

// If third arg non-null: dispatch via *(void**)ctx descriptor (+0x8 hword offset, +0xC fn ptr)
void fn_80182574(void* self, void* arg2, void* ctx) {
    if (!ctx) {
        return;
    }
    char* desc = *(char**)ctx;
    short offset = *(short*)(desc + 8);
    void (*fn)(void*) = (void (*)(void*))(*(void**)(desc + 0xC));
    fn((char*)ctx + offset);
}

// Vtable slot: +0x4C — blr stub
void fn_801825B0(void*) {}

// Vtable slots: +0x2C / +0x34 — blr stubs
void fn_801825B4(void*) {}

void fn_801825B8(void*) {}

// Jump-table target lbl_80363208 — clear word at +0x8
void fn_801825BC(void* self) {
    *(int*)((char*)self + 8) = 0;
}

// Vtable slots: +0x2C / +0x34 — blr stubs
void fn_801825C8(void*) {}

void fn_801825CC(void*) {}

// --- Frontend UI: r5→r3 destructor slots, blr stubs, SDA label / zero getters (0x801825D0..0x80182630) ---

extern void fn_80144CFC(void* p);
extern void fn_80145068(void* p);

// fn_801825D0 / fn_801825F4: stack frame, mr r3,r5, bl destructor helper, epilogue
void fn_801825D0(void* self, int arg, void* val) {
    fn_80144CFC(val);
}

void fn_801825F4(void* self, int arg, void* val) {
    fn_80145068(val);
}

void fn_80182618(void*) {}

void fn_8018261C(void*) {}

// fn_80182620: li r3, lbl_80405BEC@sda21
extern int lbl_80405BEC;
void* fn_80182620() {
    return &lbl_80405BEC;
}

// fn_80182628: li r3, 0
int fn_80182628() {
    return 0;
}

void fn_80182630(void*) {}

// --- Frontend UI: float accessors, deref wrapper, teardown calls, fn_801420xx wrappers (0x80182634..0x80182758) ---

extern void fn_8023D904(void* p);
extern void fn_8020B34C(void* p);
extern void fn_801420C4(void* p);
extern void fn_801420D4(void* p);
extern void fn_801421C8(void* p);
extern void fn_80142278(void* p);
extern void fn_801422B4(void* p);

// fn_8018267C: r3 = *(void**)r3
void* fn_8018267C(void* p) {
    return *(void**)p;
}

// fn_80182634 / fn_80182658: bl fn_8018267C; lfs f1, 0x68/0x6c(r3)
float fn_80182634(void* p) {
    void* q = fn_8018267C(p);
    return *(float*)((char*)q + 0x68);
}

float fn_80182658(void* p) {
    void* q = fn_8018267C(p);
    return *(float*)((char*)q + 0x6C);
}

// fn_80182684: lfsx f1, r3+0x18, r4*0xC
float fn_80182684(void* p, int idx) {
    return *(float*)((char*)p + 0x18 + idx * 0xC);
}

// fn_80182694: fn_8023D904(this); fn_8020B34C(this)
void fn_80182694(void* self) {
    fn_8023D904(self);
    fn_8020B34C(self);
}

// fn_801826C8..fn_80182758: vtable-style wrappers — mr r3, r5; bl fn_801420xx
void fn_801826C8(void* self, int arg, void* val) {
    fn_801420C4(val);
}

void fn_801826EC(void* self, int arg, void* val) {
    fn_801420D4(val);
}

void fn_80182710(void* self, int arg, void* val) {
    fn_801421C8(val);
}

void fn_80182734(void* self, int arg, void* val) {
    fn_80142278(val);
}

void fn_80182758(void* self, int arg, void* val) {
    fn_801422B4(val);
}

// --- Frontend UI: +0x134 word bit31 toggles and vtable fillers (0x8018277C..0x801827C0) ---
// fn_8018277C / fn_8018278C: paired jump-table targets (lbl_803640A8 / lbl_803640B0): 0xFFFF + fn ptr.
// Remaining symbols appear in standard vtables (8-byte fn,0 slots); offsets are from each vtable base.
//   fn_8018279C: lbl_8036D4E0 + 0xBC
//   fn_801827A4: lbl_8036C490 + 0x2C, lbl_8036CF50 + 0x2C, lbl_8036C848 + 0x2C, lbl_8036D070 + 0x2C
//   fn_801827A8: lbl_8036CF50 + 0xC4
//   fn_801827B0: lbl_8036C848 + 0xC4
//   fn_801827B8: lbl_8036C720 + 0x4C
//   fn_801827BC: lbl_8036C720 + 0x54
//   fn_801827C0: lbl_8036C720 + 0x5C

void fn_8018277C(void* self) {
    int* w = (int*)((char*)self + 0x134);
    *w |= 0x80000000;
}

void fn_8018278C(void* self) {
    int* w = (int*)((char*)self + 0x134);
    *w &= 0x7FFFFFFF;
}

int fn_8018279C(void*) {
    return 1;
}

void fn_801827A4(void*) {}

int fn_801827A8(void*) {
    return 1;
}

int fn_801827B0(void*) {
    return 1;
}

void fn_801827B8(void*) {}

void fn_801827BC(void*) {}

void fn_801827C0(void*) {}

// fn_80182CE0: store val at +0x16C, mirror boolean into +0x24
void fn_80182CE0(void* self, int val) {
    *(int*)((char*)self + 0x16C) = val;
    *(int*)((char*)self + 0x24) = val ? 1 : 0;
}

// --- Frontend UI destructor wrappers: prologue, mr r3,r5, bl helper, epilogue (0x801827C4..0x8018292C) ---
// Each forwards the third argument (PPC r5) as the sole argument (r3) to the listed callee.

extern void fn_80138C9C(void* p);
extern void fn_80138EC8(void* p);
extern void fn_80138B84(void* p);
extern void fn_801391A4(void* p);
extern void fn_8013951C(void* p);
extern void fn_80139698(void* p);
extern void fn_801395CC(void* p);
extern void fn_80139098(void* p);
extern void fn_801397A0(void* p);
extern void fn_801397F0(void* p);
extern void fn_80139864(void* p);

void fn_801827C4(void* self, int arg, void* val) {
    fn_80138C9C(val);
}

void fn_801827E8(void* self, int arg, void* val) {
    fn_80138EC8(val);
}

void fn_8018280C(void* self, int arg, void* val) {
    fn_80138B84(val);
}

void fn_80182830(void* self, int arg, void* val) {
    fn_801391A4(val);
}

void fn_80182854(void* self, int arg, void* val) {
    fn_8013951C(val);
}

void fn_80182878(void* self, int arg, void* val) {
    fn_80139698(val);
}

void fn_8018289C(void* self, int arg, void* val) {
    fn_801395CC(val);
}

void fn_801828C0(void* self, int arg, void* val) {
    fn_80139098(val);
}

void fn_801828E4(void* self, int arg, void* val) {
    fn_801397A0(val);
}

void fn_80182908(void* self, int arg, void* val) {
    fn_801397F0(val);
}

void fn_8018292C(void* self, int arg, void* val) {
    fn_80139864(val);
}

// --- Frontend UI destructors: trivial getters, blr stubs, +0x1A8 flags ---

// fn_80182950 / fn_80182958: return 1 (vtable query / capability getters)
int fn_80182950(void*) {
    return 1;
}

int fn_80182958(void*) {
    return 1;
}

// fn_80182960 / fn_8018297C / fn_80182980: blr stubs
void fn_80182960(void*) {}

void fn_80182964(void* self) {
    *(int*)((char*)self + 0x1A8) = 1;
}

void fn_80182970(void* self) {
    *(int*)((char*)self + 0x1A8) = 0;
}

void fn_8018297C(void*) {}

void fn_80182980(void*) {}

// --- Frontend UI constructor / vtable init (0x80182984) ---
// Compiled with TU -sdata 0 so these rodata labels use lis/addi + ADDR16_* (matches DOL).

extern char lbl_8036B758[];
extern char lbl_8036B800[];
extern char lbl_8036B688[];
extern char lbl_8036B820[];
extern "C" void fn_801E44C8(void* self);

// Constructor: four vtable roots, then base init fn_801E44C8.
//   +0x190 → lbl_8036B758: vtable for the +0x190 subobject (fn_80182C60 reads vtable from here)
//   +0x1AC → lbl_8036B800: second vtable cluster (+0x1C past the +0x190 table)
//   +0x4AC → lbl_8036B688: far vtable slot on large frontend screen layout
//   +0x30  → lbl_8036B820: primary vtable (+0x30 root dispatch / RTTI chain)
// ASM order: stw 0x190, 0x1AC, 0x4AC, 0x30; bl fn_801E44C8 (see text_801816FC.s).
#pragma dont_inline on
extern "C" void fn_80182984(void* self) {
    char* const obj = (char*)self;
    *(void**)(obj + 0x190) = (void*)lbl_8036B758;
    *(void**)(obj + 0x1AC) = (void*)lbl_8036B800;
    *(void**)(obj + 0x4AC) = (void*)lbl_8036B688;
    *(void**)(obj + 0x30) = (void*)lbl_8036B820;
    fn_801E44C8(self);
}
#pragma dont_inline off

// --- Frontend UI blr stubs, getters, and wrappers ---

// fn_801829D8: Return 5 getter (vtable slot value?)
int fn_801829D8() {
    return 5;
}

// fn_801829E0..fn_80182AD4: 15x blr stubs (vtable entries)
void fn_801829E0() {}
void fn_801829E4() {}
void fn_801829E8() {}
void fn_801829EC() {}
void fn_801829F0() {}
void fn_801829F4() {}
void fn_801829F8() {}
void fn_80182A0C() {}
void fn_80182A7C() {}
void fn_80182A80() {}
void fn_80182ACC() {}
void fn_80182AD0() {}
void fn_80182AD4() {}

// fn_801829FC: return this->field_0x08 (int field accessor)
int fn_801829FC(void* self) {
    return *(int*)((char*)self + 8);
}

// fn_80182A04: return this->field_0x0C (pointer field accessor)
void* fn_80182A04(void* self) {
    return (char*)self + 0xC;
}

// fn_80182A84: wrapper to fn_801258B4 (forwards r5 as r3)
extern void fn_801258B4(void* val);
void fn_80182A84(void* self, int a, void* val) {
    fn_801258B4(val);
}

// fn_80182AA8: wrapper to fn_801258C4 (forwards r5 as r3)
extern void fn_801258C4(void* val);
void fn_80182AA8(void* self, int a, void* val) {
    fn_801258C4(val);
}

// fn_80182AD8: complex destructor with dynamic array cleanup at +0x3D8.
//
// Dynamic array structure at +0x3D8:
//   +0x0: pointer to inner array struct
//   +0x4: outer count (number of inner arrays, checked as >0 guard)
// Inner array struct:
//   +0x0: void** data — backing pointer array (each slot is 4 bytes)
//   +0x4: int count — number of items in data[]
//   +0x8: int capacity — used for clearing (memset size = capacity * 4)
//   +0x10: int flag — if non-zero, backing data was allocated and needs clearing/freeing
//
// Iteration pattern: iterates data[0..count-1] (count is loaded from inner struct +0x4).
// For each non-null element, dispatches vtable at element+0x30: loads signed halfword
// offset at +0x38 and function pointer at +0x3C, calls fn(this+elem+voffset, 3).
// After iteration: clears backing storage, frees data pointer and inner struct,
// cleans up sub-object at +0x50 via fn_80086274, then conditionally frees self.
extern void fn_801BB9E0(void* p);
extern void fn_80086274(void* p, int flags);
extern void lbl_80190B8C(void* p, int val, int size);

struct Fn80182AD8_InnerArray {
    void** data;     // +0x0: pointer array
    int count;       // +0x4: item count
    int capacity;    // +0x8: slot count for clearing
    int pad;         // +0xC
    int flag;        // +0x10: allocation flag
};

struct Fn80182AD8_Array {
    Fn80182AD8_InnerArray* inner; // +0x0
    int count;                    // +0x4
};

void fn_80182AD8(void* self, int flags) {
    char* obj = (char*)self;
    Fn80182AD8_Array* arr = (Fn80182AD8_Array*)(obj + 0x3D8);

    if (arr->count > 0) {
        int len = arr->inner->count;
        for (int i = 0; (unsigned int)i < (unsigned int)len; i++) {
            int idx = i;
            // Modulo wrap for negative indices
            while (idx < 0) idx += arr->inner->count;
            while (idx >= arr->inner->count) idx -= arr->inner->count;

            void* item = arr->inner->data[idx];
            if (item) {
                // Vtable dispatch at item+0x30: lha/lwz/blrl pattern
                void** vt = *(void***)((char*)item + 0x30);
                short voff = *(short*)((char*)vt + 0x38);
                void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)vt + 0x3C));
                vfn((char*)item + voff, 3);
            }
        }
    }

    // Free backing array storage
    Fn80182AD8_InnerArray* inner = arr->inner;
    if (inner->flag) {
        if (inner->data) {
            lbl_80190B8C(inner->data, 0, inner->capacity << 2);
        }
    }
    inner->count = 0;

    inner = arr->inner;
    if (inner) {
        if (inner->data) {
            fn_801BB9E0(inner->data);
        }
        fn_801BB9E0(inner);
    }

    fn_80086274(obj + 0x50, 2);

    if (flags & 1) {
        fn_801BB9E0(obj);
    }
}

// fn_80182C0C: return pointer to lbl_8034B94C
extern char lbl_8034B94C;
void* fn_80182C0C() {
    return &lbl_8034B94C;
}

// fn_80182C18: return 1
int fn_80182C18() {
    return 1;
}

// fn_80182C20: thin wrapper forwarding r5 to fn_80177274
extern void* fn_80177274(void* val);
void* fn_80182C20(void* self, int arg, void* val) {
    return fn_80177274(val);
}

// fn_80182C44: blr stub
void fn_80182C44() {}

// fn_80182C48: return *(void**)((char*)this + 0xD10)
void* fn_80182C48(void* self) {
    return *(void**)((char*)self + 0xD10);
}

// fn_80182C50: return (char*)this + 0x34C
void* fn_80182C50(void* self) {
    return (char*)self + 0x34C;
}

// fn_80182C58: return (char*)this + 0x34
void* fn_80182C58(void* self) {
    return (char*)self + 0x34;
}

// fn_80182C98: return (char*)this + 0x64
void* fn_80182C98(void* self) {
    return (char*)self + 0x64;
}

// fn_80182CA0: blr stub
void fn_80182CA0() {}

// fn_80182CA4: return (char*)this + 0x138
void* fn_80182CA4(void* self) {
    return (char*)self + 0x138;
}

// --- Extern targets for thin wrappers (Group I, 0x80182D00..0x80182ED4) ---

extern void fn_801151BC(void* val);
extern void fn_80116424(void* val);
extern void fn_80115204(void* val);
extern void fn_80115564(void* val);
extern void fn_80118CD0(void* val);
extern void fn_80118D64(void* val);
extern void fn_801155B4(void* val);
extern void fn_801156F4(void* val);
extern void fn_80115840(void* val);
extern void fn_80115830(void* val);
extern void fn_80115D98(void* val);
extern void fn_80115FBC(void* val);
extern void fn_801161BC(void* val);
extern void fn_801160A0(void* val);

// 14 thin vtable dispatch wrappers: each takes (this, arg, val), copies val
// to r3, and calls the corresponding fn_80115xxx helper.

void fn_80182D00(void* self, int arg, void* val) { fn_801151BC(val); }
void fn_80182D24(void* self, int arg, void* val) { fn_80116424(val); }
void fn_80182D48(void* self, int arg, void* val) { fn_80115204(val); }
void fn_80182D6C(void* self, int arg, void* val) { fn_80115564(val); }
void fn_80182D90(void* self, int arg, void* val) { fn_80118CD0(val); }
void fn_80182DB4(void* self, int arg, void* val) { fn_80118D64(val); }
void fn_80182DD8(void* self, int arg, void* val) { fn_801155B4(val); }
void fn_80182DFC(void* self, int arg, void* val) { fn_801156F4(val); }
void fn_80182E20(void* self, int arg, void* val) { fn_80115840(val); }
void fn_80182E44(void* self, int arg, void* val) { fn_80115830(val); }
void fn_80182E68(void* self, int arg, void* val) { fn_80115D98(val); }
void fn_80182E8C(void* self, int arg, void* val) { fn_80115FBC(val); }
void fn_80182EB0(void* self, int arg, void* val) { fn_801161BC(val); }
void fn_80182ED4(void* self, int arg, void* val) { fn_801160A0(val); }

// --- Frontend UI init/teardown pair (0x80182A10 / 0x80182A44) ---

extern void fn_80167060(void* self);
extern void fn_80166E80(void* self);
extern void fn_800DB0E0(void* p);
extern void fn_800DB1B8(void* p);

// fn_80182A10: Init — calls fn_80167060(this), then fn_800DB0E0(this + 0x8).
// fn_80167060 likely performs base-class / vtable initialization on self.
// fn_800DB0E0 initializes the sub-object at field +0x8 (possibly a label, widget, or UI element).
void fn_80182A10(void* self) {
    fn_80167060(self);
    fn_800DB0E0((char*)self + 0x8);
}

// fn_80182A44: Teardown — calls fn_800DB1B8(this + 0x8), then fn_80166E80(this).
// Mirror of fn_80182A10: tears down the +0x8 sub-object first, then the base object.
void fn_80182A44(void* self) {
    fn_800DB1B8((char*)self + 0x8);
    fn_80166E80(self);
}

// --- fn_801EA1A8 cluster (avatar collision query solver): FMADD contact transform slab ---
// Built as part of this TU until `config/G2FE78/splits.txt` moves `0x801EA1A8..0x801F09EC` to its
// own object (see docs/prd/avatar_collision_query_solver.md).
#include "text_801EA1A8.cpp"
