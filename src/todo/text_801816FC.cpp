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
// - ThreeSlotSelector (0x80181DB4..0x80181DF8): see struct ThreeSlotSelector — +0x5C hasSelection,
//   +0x60 + slot*4 slotEnabled[3]; paired .sdata word lbl_80404EE0 (Get/SetSharedWord).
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
// - Group F / UiObject destructor family (frontend UI destructor notes):
//   * UiObject8037F4F8_Destroy (0x80182290, 0x74): non-trivial — *(this+0xC)=lbl_8037F4F8,
//     lbl_80405730=0, fn_802D6D6C(this+0x21C,2), fn_802D6D6C(this+0x30,2), then base
//     *(this+0xC)=lbl_80345390 and optional fn_801BB9E0 when (flags & 1).
//   * Ten 0x34 symbols (0x80182304..0x8018236C and 0x8018240C..0x80182510): identical
//     machine code at each address — *(this+0xC)=lbl_80345390; fn_801BB9E0(this) only
//     when (flags & 1). Symbol names map to distinct rodata vtables for type identity;
//     the destroy prologue does not reinstall those tables.
//   * UiObject8036EA28_Destroy (0x801823A0, 0x6C): mid — sub-vt lbl_8036EA28 at +0x144,
//     lbl_8036E9E8 at +0xC, fn_801CA458(this+0x12C,0), then same base lbl_80345390 + free.
// - Group G (frontend UI destructor notes, 0x80182544..0x80182980): fn_80182984 UI vtable
//   surface — keep symbols as fn_* but read roles from this list when wiring constructors:
//   * No-op / blr: 0x80182544; 0x801825B0/B4/B8; 0x801825C8/CC; 0x80182618/1C; 0x80182630;
//     0x801827A4; 0x801827B8/BC/C0; 0x80182960; 0x8018297C; 0x80182980.
//   * Init three floats at +0x14..+0x1C from lbl_803737B0: 0x80182548.
//   * Subobject pointer: this + row*0x38 + 0x26A8: 0x80182564.
//   * Optional ctx dispatch (descriptor +0x8 hword, +0xC fn): 0x80182574.
//   * Clear *(int*)(this+8): 0x801825BC (jump-table lbl_80363208).
//   * r5 forwarded to destructor helpers: 0x801825D0→fn_80144CFC, 0x801825F4→fn_80145068.
//   * SDA label addr / zero: 0x80182620 (&lbl_80405BEC), 0x80182628 (0).
//   * Deref + float path: 0x8018267C *(void**)p; 0x80182634/+0x68, 0x80182658/+0x6C;
//     0x80182684 indexed float at +0x18 + idx*0xC.
//   * Teardown pair: 0x80182694 → fn_8023D904 then fn_8020B34C.
//   * r5→fn_801420xx: 0x801826C8→fn_801420C4, 0x801826EC→fn_801420D4, 0x80182710→fn_801421C8,
//     0x80182734→fn_80142278, 0x80182758→fn_801422B4.
//   * Word at +0x134: set bit31 0x8018277C, clear bit31 0x8018278C.
//   * int return 1: 0x8018279C, 0x801827A8, 0x801827B0, 0x80182950, 0x80182958.
//   * r5→fn_80138xxx destructors: 0x801827C4..0x8018292C (C9C, EC8, B84, 1A4, 51C, 698, 5CC, 098, 7A0, 7F0, 864).
//   * int flag at +0x1A8: 0x80182964 (=1), 0x80182970 (=0).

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

// --- Group F: UiObject destructors (0x80182290..0x80182510); see file header for shapes ---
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

// Shared 0x540-byte frontend menu row used by UnlockablesMenuState/Screen and AudioSettingsScreen
// destructors (asm: subi cursor, 0x540; lwz r9, 0x198(cursor); lha 8(r9); lwz 0xc(r9); blrl; r4=0).
// The pointer at +0x198 is a destroy descriptor (vtable-like): s16 base adjustment at +8, code ptr at +0xC.
struct FrontendUiMenuRow540 {
    char beforeDestroyDescriptor_[0x198];
    void* destroyDescriptor;
    char afterDestroyDescriptor_[0x540 - 0x19C];
};

enum {
    kFrontendUiMenuRowStride = 0x540,
    kFrontendUiMenuRowDestroyDescriptorOff = 0x198,
};

typedef FrontendUiMenuRow540 UnlockablesMenuRow; // same slot layout in unlockables-specific arrays

static inline void FrontendUiMenuRow540_CallDestroy(void* rowBase) {
    char* row = (char*)rowBase;
    void** desc = *(void***)(row + kFrontendUiMenuRowDestroyDescriptorOff);
    short thisAdjust = *(short*)((char*)desc + 8);
    void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xC));
    vfn(row + thisAdjust, 0);
}

extern "C" {
// Collision-shape notes: sphere bounds scale (2.0f in .sdata2)
extern float lbl_80406F90;

// Shared base vtable installed at this+0x30 during avatar shape teardown (rodata 0x8037FC10).
extern char gAvatarCollisionShapeVtable[];

// AvatarCollisionObb layout (asm 0x801816FC destructor + 0x80181914 GetBounds):
//   +0x30  void*   vtable slot → gAvatarCollisionShapeVtable (fn_801816FC stw).
//   +0x40  embedded list node / subobject — header + descriptor at +0x10 (vtable-style dispatch)
//   +0x44  int     guard — non-zero enables +0x40 path in destructor
//   +0x48  doubly-linked list node { head ptr, next, prev, ... } embedded in the OBB object
//   +0x5C  geometry cluster base (`addi r6, r8, 0x5c` in GetBounds).
//   +0x6C  float[3] OBB half-extents ex,ey,ez (`addi r7, r8, 0x6c`; lwz/lfs extent path).
//   +0x7C  float* row-major 3×3 rotation R (`lwz r9, 0x20(r6)` — issue “+0x20” is rel. to +0x5C).
//   +0x80  float* center vec3 (`lwz r9, 0x24(r6)`); min/max axis-0 uses c[0], axis-1 uses c[2].
//
// `AvatarCollisionObbGeometry` is the tail starting at +0x5C; GetBounds projects |R|·e onto
// world columns 0 and 2 only (planar AABB slice; see asm 0x80181914..0x80181ACC).
struct AvatarCollisionObbGeometry {
    char padBeforeExtents_[0x10];  // +0x5C .. +0x6B (reserved / padding in DOL)
    float halfExtent[3];           // +0x6C ex, ey, ez
    float* rotationRows;           // +0x7C — lwz 0x20(r6)
    float* center;                 // +0x80 — lwz 0x24(r6)
};

struct AvatarCollisionObb {
    char collisionPrefix_[0x5C];
    AvatarCollisionObbGeometry geom;
};

// Hash/open-addressing bucket header at *(AvatarCollisionSlot40::head) (asm 0x80181760..0x801817DC).
struct AvatarCollisionSlot40Head {
    void* slots;   // +0
    int pad4;
    int pad8;
    int chainKey;  // +0xc — compared to slot->nodeKey
    int headIdx;   // +0x10
};

// Subobject at OBB+0x40 when guard at +0x44 is non-zero (asm 0x8018172C..0x801817F8).
struct AvatarCollisionSlot40 {
    AvatarCollisionSlot40Head* head;  // +0 — null ⇒ r4=3 dispatch only
    int idxNext;                        // +4
    int idxSelf8;                       // +8 — byte offset into slots[]
    int nodeKey;                        // +0xc
    void* vtDesc;                       // +0x10 — lha +8 / lwz +0xc → blrl, r4 = 2 or 3
};

// Descriptor at *(void**)(slot + 0x10): s16 offset at +8, fn ptr at +0xc (r4 = kind).
static inline void AvatarCollision_CallVtDesc(void* anchor, void* desc, int kind) {
    short dOff = *(short*)((char*)desc + 8);
    void (*vfn)(void*, int) = (void (*)(void*, int))(*(void**)((char*)desc + 0xc));
    vfn((char*)anchor + dOff, kind);
}

// fn_801816FC: Avatar collision OBB destructor (0x801816FC..0x80181910, size 0x218). Machine
// sibling of fn_80181AE4; kept as its own symbol for correct PC-relative `bl fn_801BB9E0`.
//
// Offsets exercised by this dtor (see `AvatarCollisionObb` / collision-shape notes):
//   +0x30 — vtable slot: store `gAvatarCollisionShapeVtable` (shared avatar shape base vt).
//   +0x40 — owned subobject pointer (`AvatarCollisionSlot40*`) when +0x44 guard non-zero;
//            descriptor at slot+0x10 drives `blrl` with r4=2 (head non-null: unlink chain) or
//            r4=3 (head null: teardown-only path).
//   +0x48 — embedded list node on `this` (outer ptr at *node, inner object +0x30 back-link,
//            manual doubly-linked splice, second vt r4=2 on the link object, hash-style removal,
//            then zero words through +0x10 inclusive).
#pragma dont_inline on
void fn_801816FC(AvatarCollisionObb* self, int flags) {
    char* const thisPtr = (char*)self;
    *(void**)(thisPtr + 0x30) = (void*)&gAvatarCollisionShapeVtable;

    if (*(int*)(thisPtr + 0x44)) {
        AvatarCollisionSlot40* const slot = *(AvatarCollisionSlot40**)(thisPtr + 0x40);
        if (slot) {
            if (slot->head) {
                AvatarCollision_CallVtDesc(slot, slot->vtDesc, 2);

                AvatarCollisionSlot40Head* const headBase = slot->head;
                int kNode = slot->nodeKey;
                int kHead = headBase->chainKey;
                if (kNode == kHead) {
                    int nxt = slot->idxNext;
                    headBase->headIdx = nxt;
                    if (nxt == -1) {
                        headBase->chainKey = 0;
                    } else {
                        char* arr = (char*)headBase->slots;
                        char* sl = arr + nxt;
                        int lk = *(int*)(sl + 0xc);
                        headBase->chainKey = lk;
                        *(int*)(sl + 8) = lk;
                    }
                } else {
                    char* arr = (char*)headBase->slots;
                    int off8 = slot->idxSelf8;
                    int idx = slot->idxNext;
                    char* sl = arr + off8;
                    *(int*)(sl + 4) = idx;
                    idx = slot->idxNext;
                    if (idx != -1) {
                        arr = (char*)headBase->slots;
                        off8 = slot->idxSelf8;
                        sl = arr + idx;
                        *(int*)(sl + 8) = off8;
                    }
                }
            } else {
                AvatarCollision_CallVtDesc(slot, slot->vtDesc, 3);
            }
        }
    }

    // +0x48: embedded list anchor at this+0x48 (asm 0x801817F8..0x801818EC). Unlink from
    // wrapper `outer` / `inner`, vt-dispatch r4=2 on link+descriptor, then hash-style removal + clear.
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
        AvatarCollision_CallVtDesc(link, *(void**)(link + 0x10), 2);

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

// Avatar collision sphere: destructor (fn_80181AE4) only touches offsets below 0x60; bounds code reads
// world-space vec3 at +0x60 and radius at +0x6C (asm 0x80181D0C..0x80181D1C, lfs + fmuls lbl_80406F90).
//
// Through +0x58 the in-memory layout matches the shared avatar collision-shape prefix documented on
// `AvatarCollisionObb` (+0x30 base vtable, +0x40 slot, +0x44 guard, +0x48 embedded list). The C below
// keeps explicit `char*` loads for +0x40/+0x48 to stay close to DOL codegen (see `fn_801816FC` and
// `AvatarCollisionSlot40` for the typed reading of the same fields).
struct AvatarCollisionSphere {
    char padBeforeGeom_[0x60];
    float center[3];  // +0x60 — contiguous xyz (r8 = this+0x60 in GetBounds asm)
    float radius;     // +0x6C — scaled by lbl_80406F90 (2.0f) before AABB half-extent
};

// fn_80181AE4: Avatar collision sphere destructor (0x80181AE4, size 0x218).
// Machine twin of fn_801816FC: stw gAvatarCollisionShapeVtable at +0x30; +0x40/+0x48 paths are the
// same open-hash unlink and lha/lwz/blrl vt dispatch (r4=2 or 3 on the +0x40 branch; r4=2 on link);
// `flags & 1` → fn_801BB9E0(this) (andi. on r28 in asm).
#pragma dont_inline on
void fn_80181AE4(AvatarCollisionSphere* self, int flags) {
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

// AvatarCollisionObb_GetBounds (0x80181914): planar AABB slice for an avatar OBB (two world axes).
//
// Output `Bounds` layout (matches asm stores; differs from AvatarCollisionSphere_GetBounds):
//   +0x00  int   type — 0 (stw r0,0(r4) with r0 cleared).
//   +0x04  float min axis 0
//   +0x08  float min axis 1
//   +0x0C  float max axis 0
//   +0x10  float max axis 1
// (Only these two axes; no third min/max pair in this function.)
//
// Projection math (row-major R = geom.rotationRows, e = halfExtent): column 0 then column 2 —
//   half0 = |R00|e0+|R10|e1+|R20|e2  (asm lfs rot[0],[3],[6] / indices 0,0xc,0x18),
//   half1 = |R02|e0+|R12|e1+|R22|e2  (asm lfs +8,+0x14,+0x20).
// Center samples: c0 = center[0], c1 = center[2] (lfs +0 and +8 from center ptr).
//
// DOL builds a padded 4×4-style matrix on stack and splats lbl_803737A0 (0.0f) into unused cells;
// this C collapses to the same half-extent scalars — expect low objdiff % until a stack-shaped port.
#pragma dont_inline on
int AvatarCollisionObb_GetBounds(AvatarCollisionObb* self, void* outBounds) {
    typedef union {
        float f;
        int i;
    } FloatInt;

    char* const out = (char*)outBounds;
    float* const rotM = self->geom.rotationRows;
    float* const center = self->geom.center;

    *(int*)out = 0;

    FloatInt ex;
    FloatInt ey;
    FloatInt ez;
    ex.i = *(int*)&self->geom.halfExtent[0];
    ey.i = *(int*)&self->geom.halfExtent[1];
    ez.i = *(int*)&self->geom.halfExtent[2];

    float m00 = rotM[0];
    float m01 = rotM[3];
    float m02 = rotM[6];
    float half0 =
        TakAbsF32(m00) * ex.f + TakAbsF32(m01) * ey.f + TakAbsF32(m02) * ez.f;

    float c0 = center[0];
    *(float*)(out + 0x04) = c0 - half0;
    *(float*)(out + 0x0C) = c0 + half0;

    float r02 = rotM[2];
    float r12 = rotM[5];
    float r22 = rotM[8];
    float half1 =
        TakAbsF32(r02) * ex.f + TakAbsF32(r12) * ey.f + TakAbsF32(r22) * ez.f;

    float c1 = center[2];
    *(float*)(out + 0x08) = c1 - half1;
    *(float*)(out + 0x10) = c1 + half1;

    return 1;
}
#pragma dont_inline off

// AvatarCollisionSphere_GetBounds (0x80181CFC)
//
// Geometry: see `AvatarCollisionSphere` — center[3] @ +0x60, radius @ +0x6C; extent = radius * lbl_80406F90.
//
// Output bounds: stw type=2 @ 0(r4); min xyz float bits @ +0x2C/+0x30/+0x34; max @ +0x38/+0x3C/+0x40
// (stfs to stack then lwz/stw preserves float bit patterns like the DOL).
#pragma dont_inline on
int AvatarCollisionSphere_GetBounds(AvatarCollisionSphere* self, void* outBounds) {
    typedef union {
        float f;
        int i;
    } FloatInt;

    char* const out = (char*)outBounds;
    char* const minBase = out + 0x2C;
    char* const maxBase = out + 0x38;

    *(int*)out = 2;

    const float scale = lbl_80406F90;
    float extent = self->radius * scale;
    float cx = self->center[0];
    float cy = self->center[1];
    float cz = self->center[2];

    FloatInt spill[3];
    spill[0].f = cx - extent;
    spill[1].f = cy - extent;
    spill[2].f = cz - extent;
    *(int*)(out + 0x2C) = spill[0].i;
    *(int*)(minBase + 8) = spill[2].i;
    *(int*)(minBase + 4) = spill[1].i;

    cx = self->center[0];
    cy = self->center[1];
    cz = self->center[2];
    spill[0].f = cx + extent;
    spill[1].f = cy + extent;
    spill[2].f = cz + extent;
    *(int*)(out + 0x38) = spill[0].i;
    *(int*)(maxBase + 4) = spill[1].i;
    *(int*)(maxBase + 8) = spill[2].i;

    return 1;
}
#pragma dont_inline off

// Collision-shape notes: string id for avatar OBB collision (rodata 0x8034B930)
extern const char gAvatarCollisionObbName[];

const char* AvatarCollisionObb_GetName(void) {
    return gAvatarCollisionObbName;
}

// AvatarCollisionSphere_GetName (0x80181DA8): lis/addi rodata pointer; ignores implicit this in r3.
// Collision-shape notes: string id for avatar sphere collision (rodata 0x8034B934)
extern const char gAvatarCollisionSphereName[];

const char* AvatarCollisionSphere_GetName(void) {
    return gAvatarCollisionSphereName;
}

// Frontend UI destructor notes, Group A (+ asm text_801816FC.s 0x80181DD8..0x80181DEC):
//   SetHasSelection: stw r4, 0x5c(r3)
//   SetSlotEnabled: slwi r4,r4,2; addi r3,r3,0x60; stwx r5,r3,r4  -> int[3] at +0x60..+0x68
struct ThreeSlotSelector {
    char prefix_[0x5C];
    int hasSelection;
    int slotEnabled[3];
};

void ThreeSlotSelector_SetHasSelection(ThreeSlotSelector* self, int value) {
    self->hasSelection = value;
}

#pragma dont_inline on
void ThreeSlotSelector_SetSlotEnabled(ThreeSlotSelector* self, int slot, int enabled) {
    slot <<= 2;
    self = (ThreeSlotSelector*)((char*)self + 0x60);
    *(int*)((char*)self + slot) = enabled;
}
#pragma dont_inline off

void ThreeSlotSelector_EnableSlot(ThreeSlotSelector* self, int slot) {
    ThreeSlotSelector_SetSlotEnabled(self, slot, 1);
}

// Group B notes: module .sdata word 0x80404EE0 (DOL init 1). Vtable lbl_80373448 slots +0x20/+0x28
// virtual get/set (between fn_80052DA4 / fn_80052EAC): lwz r3 / stw r4 @lbl_80404EE0@sda21(r0).
extern int lbl_80404EE0; // semantic: gThreeSlotSelectorSharedWord

int ThreeSlotSelector_GetSharedWord(void) {
    return lbl_80404EE0;
}

void ThreeSlotSelector_SetSharedWord(ThreeSlotSelector* /*unused_this*/, int value) {
    lbl_80404EE0 = value;
}

// --- Unlockables menu: 0x540-byte row type + state/screen layouts ---
//
// UnlockablesMenuItem (>= 0x9FC bytes; user field at +0x9F8).
// Teardown call order matches 0x80181E18..0x80181E5C (not ascending offset order):
//   +0x85C, +0x6C0, +0x524, +0x388 — fn_802D2124(..., 2); +0x19C — fn_802D6D6C(..., 2);
//   then fn_802D2124(this, flags) (base / conditional free lives inside that helper).
// UnlockablesMenuItem_GetUserData: *(void**)(this + 0x9F8).
//
// UnlockablesMenuRow == FrontendUiMenuRow540 (see struct / kFrontendUiMenuRow* above).
// Reverse walk: exclusive upper cursor; each step subtracts kFrontendUiMenuRowStride until
// cursor == inclusive low (unlockables: parent+0x354..+0x4254; audio: (this+0x20000)+0x4AC..+0x43AC).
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
        cur -= kFrontendUiMenuRowStride;
        FrontendUiMenuRow540_CallDestroy(cur);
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
        cur -= kFrontendUiMenuRowStride;
        FrontendUiMenuRow540_CallDestroy(cur);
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
//   +0x204AC .. +0x243AC  Twelve kFrontendUiMenuRowStride slots (exclusive upper at +0x243AC).
//                         Destroy descriptor at +kFrontendUiMenuRowDestroyDescriptorOff (see
//                         FrontendUiMenuRow540_CallDestroy).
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
        cur -= kFrontendUiMenuRowStride;
        FrontendUiMenuRow540_CallDestroy(cur);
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

// --- Memory card UI teardown (Group E notes)
//
// Rodata destroy slots (vt+0x0C), from `build/G2FE78/asm/auto_03_80344B40_rodata.s`:
//   gMemoryCardScreenBaseVtable   (0x803715E8) → fn_80043D10 (shared base teardown; both public
//     destroys below end in this helper).
//   gMemoryCardProblemDialogVtable (0x80370C60) → MemoryCardProblemDialog_Destroy
//   gMemoryCardFileOpScreenVtable  (0x80371128) → MemoryCardFileOpScreen_Destroy
// Intermediate tables (same slot layout; Impl symbols used before concrete screen vtables):
//   lbl_80370790 (0x80370790) → MemoryCardProblemDialog_DestroyImpl
//   lbl_8036FEC8 (0x8036FEC8) → MemoryCardFileOpScreen_DestroyImpl
//
// Wrapper vs DestroyImpl (ASM ground truth; not the same as "public always calls Impl"):
// - MemoryCardProblemDialog_Destroy (0x80182134, 0x20) is only prologue + `bl fn_80043D10`
//   with (this, flags) preserved. It does not call MemoryCardProblemDialog_DestroyImpl in this TU.
//   Impl (0x80182154) is the subobject path: fn_802D6D6C/ fn_802D2124 on this+0x40000 slots, then
//   the same base helper fn_80043D10. Base teardown / optional heap release lives in fn_80043D10
//   (not the raw fn_801BB9E0 pattern used by tiny UiObject destructors below).
// - MemoryCardFileOpScreen_Destroy (0x801820DC) runs two fn_802CE3F8(..., 2) cleanups at
//   this+0x51174 and this+0x46668 (addis/addi form in ASM), then fn_80043D10(this, flags).
//   DestroyImpl (0x801821A8) is the single fn_802CE3F8(this, flags) tail used when callers only
//   need that slice on `this` (vtable slot / partial destroy), not the two fixed subobject passes.

// MemoryCardProblemDialog_Destroy: public destroy; delegate to memory-card screen base dtor only.
void MemoryCardProblemDialog_Destroy(void* self, int flags) {
    fn_80043D10(self, flags);
}

// MemoryCardProblemDialog_DestroyImpl: teardown subobjects at +0x46804 / +0x46668 (high half 0x4), then base.
void MemoryCardProblemDialog_DestroyImpl(void* self, int flags) {
    char* obj = (char*)self;
    char* base = obj + 0x40000;
    fn_802D6D6C(base + 0x6804, 2);
    fn_802D2124(base + 0x6668, 2);
    fn_80043D10(self, flags);
}

// MemoryCardFileOpScreen_Destroy: two fn_802CE3F8 passes, then fn_80043D10(this, flags).
void MemoryCardFileOpScreen_Destroy(void* self, int flags) {
    char* obj = (char*)self;
    char* p1 = obj + (5 << 16);
    fn_802CE3F8(p1 + 0x1174, 2);
    char* p2 = obj + (4 << 16);
    fn_802CE3F8(p2 + 0x6668, 2);
    fn_80043D10(self, flags);
}

// MemoryCardFileOpScreen_DestroyImpl: single fn_802CE3F8(this, flags) (minimal file-op dtor slot).
void MemoryCardFileOpScreen_DestroyImpl(void* self, int flags) {
    fn_802CE3F8(self, flags);
}

// --- FrontendState34 (vtable gFrontendState34Vtable @ 0x8036EB30): partial layout ---
// Vtable / destroy chain (rodata `gFrontendState34Vtable`, build asm auto_03_80344B40_rodata.s):
//   First slot group is three `.4byte 0`; the word at vt+0x0C is `FrontendState34_Destroy`.
//   Local dtor (here) clears +0x168C / +0x14F0, then tail-calls `fn_8005F980` (base continuation).
//   `fn_8005F980` (0x8005F980..0x8005FADC) stores `lbl_8036EF50` at this+0x198, calls `fn_8005FC1C`,
//   runs the large shared subobject batch (fn_802D6D6C / fn_802D2124 on the fixed offset ring),
//   and ends with `fn_802D2124(this, flags)` — that is the DOL “teardown past FrontendState34”.
// Widget (+0x4E2C) vs mirror (+0x6B10):
//   The widget blob at +0x4E2C is toggled with fn_802D3DB4 vs fn_802D3E30 (asm branches
//   at 0x801821E0..0x80182208). The word at +0x6B10 duplicates the *effective* on/off
//   state as a cheap int for other frontend code: it is set to 1 only when the caller
//   passes a non-zero `enabled` *and* the gate pointer at +0x810C is non-null; otherwise
//   the disable helper runs and the mirror is 0 (second half 0x80182208..0x80182228 mirrors
//   the same gate test as the first half). So +0x6B10 is not a raw argument copy — it
//   tracks “widget is logically shown” only when the optional +0x810C context exists.
// Offsets referenced by FrontendState34_SetWidgetEnabled / FrontendState34_Destroy:
//   +0x14F0  sub-object — fn_802D2124(..., 2) in Destroy
//   +0x168C  sub-object — fn_802D6D6C(..., 2) in Destroy
//   +0x4E2C  widget — enable/disable helpers fn_802D3DB4 / fn_802D3E30
//   +0x6B10  int — cached effective enabled (0 or 1), see above
//   +0x810C  void* — gate; both fn_802D3DB4 and mirror=1 require this != NULL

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

// UiObject8037F4F8_Destroy (0x80182290): only Group F path that touches lbl_8037F4F8 / SDA /
// embedded subobjects before falling back to lbl_80345390 (contrast 0x34 base-only twins below).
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

// 0x34 template: *(this+0xC)=lbl_80345390; free when (flags & 1) — duplicated for each symbol.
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

// 0x6C path: leaf + base vtables, fn_801CA458, then same lbl_80345390 + optional free as 0x34.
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

// 0x34 base-vtable + optional free (same template as 0x80182304..0x8018236C; DOL duplicates).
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

// fn_80182C60 / fn_80182CAC: GameCube/MWCC "vtable + this-adjust + code ptr" dispatch (lha/lwz/blrl).
//
// +0x190 convention (fn_80182984 stores lbl_8036B758 at this+0x190): read vtable from the first
// word of the embedded subobject at this+0x190. Slot uses vt+0x78 (signed this-adjust from
// (char*)this+0x190) and vt+0x7C (function pointer). The virtual callee receives adjusted `this`
// in r3; r4.. are not touched by this thunk so extra arguments pass through from the caller.
//
// +0x30 convention: read vtable from *(this+0x30). Slot uses vt+0x128 (signed adjust from the
// outer object base — there is no add-to-this+0x30 before applying the halfword) and vt+0x12C
// (function pointer). Same register pass-through as above.
int fn_80182C60(void* self, int arg) {
    void** vtable = *(void***)((char*)self + 0x190);
    short adj = *(short*)((char*)vtable + 0x78);
    int (*fn)(void*, int) = (int (*)(void*, int))*(void**)((char*)vtable + 0x7C);
    void* adjusted = (char*)self + 0x190 + adj;
    return fn(adjusted, arg);
}

int fn_80182CAC(void* self, int arg) {
    void** vtable = *(void***)((char*)self + 0x30);
    short adj = *(short*)((char*)vtable + 0x128);
    int (*fn)(void*, int) = (int (*)(void*, int))*(void**)((char*)vtable + 0x12C);
    void* adjusted = (char*)self + adj;
    return fn(adjusted, arg);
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

// fn_801829E0..fn_801829F8: blr-only vtable stubs
void fn_801829E0() {}
void fn_801829E4() {}
void fn_801829E8() {}
void fn_801829EC() {}
void fn_801829F0() {}
void fn_801829F4() {}
void fn_801829F8() {}

// fn_801829FC: lwz r3, 0x8(r3)
int fn_801829FC(void* self) {
    return *(int*)((char*)self + 8);
}

// fn_80182A04: addi r3, r3, 0xC — address of field at +0xC
void* fn_80182A04(void* self) {
    return (char*)self + 0xC;
}

// fn_80182A0C: blr
void fn_80182A0C() {}

// --- Init / teardown pair (0x80182A10 / 0x80182A44), inverse call order on +0x8 sub-object ---
extern void fn_80167060(void* self);
extern void fn_80166E80(void* self);
extern void fn_800DB0E0(void* p);
extern void fn_800DB1B8(void* p);

// Init: fn_80167060(this); fn_800DB0E0(this + 0x8)
void fn_80182A10(void* self) {
    fn_80167060(self);
    fn_800DB0E0((char*)self + 0x8);
}

// Teardown: fn_800DB1B8(this + 0x8); fn_80166E80(this)
void fn_80182A44(void* self) {
    fn_800DB1B8((char*)self + 0x8);
    fn_80166E80(self);
}

// fn_80182A7C, fn_80182A80, fn_80182ACC, fn_80182AD0, fn_80182AD4: blr-only stubs
void fn_80182A7C() {}
void fn_80182A80() {}
void fn_80182ACC() {}
void fn_80182AD0() {}
void fn_80182AD4() {}

// fn_80182A84 / fn_80182AA8: mr r3, r5; bl fn_801258B4 / fn_801258C4
extern void fn_801258B4(void* val);
void fn_80182A84(void* self, int a, void* val) {
    fn_801258B4(val);
}

extern void fn_801258C4(void* val);
void fn_80182AA8(void* self, int a, void* val) {
    fn_801258C4(val);
}

// fn_80182AD8 (0x80182AD8..0x80182C08): destructor for the fn_80182984 UI object; tears down a
// pointer dynamic array rooted at this+0x3D8, then this+0x50, then optional self free.
//
// --- Backing store at this+0x3D8 (`FrontendUiPtrDynArray` / asm r29 = this+0x3D8) ---
//   +0x0: inner — pointer to inner header (lwz from 0(r29); see 0x80182B00, 0x80182B14)
//   +0x4: outerCount — skip element loop if zero (lwz/cmpwi 0x80182AF4..0x80182AFC)
//
// Inner header (same pointer as Ghidra “items[0]”):
//   +0x0: data — void** slab (lwz r3 before lwzx at 0x80182B34..0x80182B50)
//   +0x4: count — element count in `data` (r30 / lwz 0x4(r9) at 0x80182B08; loop bound 0x80182B7C)
//   +0x8: capacity — dword slots for lbl_80190B8C clear size (slwi<<2 at 0x80182BA4..0x80182BAC)
//   +0xC: (padding / unknown; not read in this dtor)
//   +0x10: ownsData — non-zero => memset backing via lbl_80190B8C then zero length (0x80182B88..0x80182BB4)
//
// Element loop (0x80182B14..0x80182B80): index i in r0; normalize into [0,count) with add/sub
// against count (0x80182B2C..0x80182B48) then lwzx from `data`. Each non-null pointer gets
// virtual call: vtable from *(item+0x30), lha +0x38 / lwz +0x3C, blrl with r4=3 (0x80182B5C..0x80182B74).
//
// Tail: fn_801BB9E0(data) then fn_801BB9E0(inner) if inner non-null (0x80182BC4..0x80182BD8);
// fn_80086274(this+0x50, 2) (0x80182BDC..0x80182BE4); fn_801BB9E0(this) if flags&1 (0x80182BE8..0x80182BF4).
extern void fn_801BB9E0(void* p);
extern void fn_80086274(void* p, int flags);
extern void lbl_80190B8C(void* p, int val, int size);

struct Fn80182AD8_InnerArray {
    void** data;     // +0x0
    int count;       // +0x4 — r30 in element loop
    int capacity;    // +0x8 — <<2 for lbl_80190B8C size
    int pad;         // +0xC — not read here
    int flag;        // +0x10 — ownsData / memset path (0x80182B88)
};

struct Fn80182AD8_Array {
    Fn80182AD8_InnerArray* inner; // +0x0
    int count;                    // +0x4 — outer guard (0x80182AF4)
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

// --- Group I tail (0x80182C0C..0x80182ED4): rodata accessor, thin wrappers, address returns, and
//     r5→fn_80115xxx stubs. Virtual dispatch thunks fn_80182C60 (+0x190 / vt+0x78..0x7C) and
//     fn_80182CAC (+0x30 / vt+0x128..0x12C) are earlier in this TU; conditional +0x16C/+0x24:
//     fn_80182CE0.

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
