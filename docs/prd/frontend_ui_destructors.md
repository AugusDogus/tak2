# PRD: Frontend UI Destructors and Vtable Stubs

## Summary
Destructor teardown and trivial vtable dispatch stubs for a family of frontend UI screen objects: ThreeSlotSelector, Unlockables Menu, Audio Settings, Memory Card dialogs, FrontendState34, and a large set of anonymous UiObject wrappers.

## Context
- **Address range:** 0x80181DB4..0x80182EF8
- **Cluster:** work_queue.json priority 1
- **Size:** 0x5124 bytes, 130 functions
- **Source unit:** src/todo/text_801816FC.cpp
- **Subsystem:** frontend/UI

## Why this matters
- These functions are the teardown/destroy path for multiple frontend screens. Every frontend menu flow eventually routes through one of these destructors.
- The 40+ vtable stub functions (blr-only or trivial getters) define the behavioral interface for a large UI object hierarchy. Understanding their slot assignments is needed before decompiling the constructors and update logic.
- `fn_80182984` sets up vtable slots at +0x30, +0x190, +0x1AC, +0x4AC with labels from `lbl_8036B758`, `lbl_8036B800`, `lbl_8036B688`, `lbl_8036B820`. This constructor establishes the inheritance chain for one of the main UI classes.
- `fn_80182AD8` is a 308-byte destructor with array iteration and cleanup that processes elements from a dynamic array at +0x3D8.
- Memory card UI functions cross-reference `gMemoryCardProblemDialogVtable` (0x80370C60), `gMemoryCardFileOpScreenVtable` (0x80371128), and `gMemoryCardScreenBaseVtable` (0x803715E8).

## Scope

### Group A: ThreeSlotSelector (3 functions, 60 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| ThreeSlotSelector_EnableSlot | 0x80181DB4 | 36 | Wrapper: SetSlotEnabled(slot, 1) |
| ThreeSlotSelector_SetHasSelection | 0x80181DD8 | 8 | this->hasSelection = value (+0x5C) |
| ThreeSlotSelector_SetSlotEnabled | 0x80181DE0 | 16 | this->slotEnabled[slot] = enabled (+0x60 + slot*4) |

### Group B: Small global getters (2 functions, 16 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| fn_80181DF0 | 0x80181DF0 | 8 | Return sda21 lbl_80404EE0 |
| fn_80181DF8 | 0x80181DF8 | 8 | Set sda21 lbl_80404EE0 = value |

### Group C: Unlockables Menu (3 functions, 540 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| UnlockablesMenuItem_Destroy | 0x80181E00 | 116 | Destroys subobjects at +0x19C, +0x388, +0x524, +0x6C0, +0x85C via fn_802D2124/fn_802D6D6C, then frees self |
| UnlockablesMenuItem_GetUserData | 0x80181E74 | 8 | Return *(this + 0x9F8) |
| UnlockablesMenuState_Destroy | 0x80181E7C | 176 | Iterates 0x540-byte elements backwards calling vtable destroy; cleans up at +0x1B8, +0x10 |
| UnlockablesMenuScreen_Destroy | 0x80181F2C | 252 | Same pattern as State but with +0x30000 subobjects (+0x44E4, +0x4680, +0x481C, +0x49B8, +0x4B54, +0x4CF0) |

### Group D: Audio Settings (1 function, 180 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| AudioSettingsScreen_Destroy | 0x80182028 | 180 | Iterates 0x540-byte elements; cleans subobjects from +0x20310 |

### Group E: Memory Card UI (5 functions, 316 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| MemoryCardFileOpScreen_Destroy | 0x801820DC | 88 | File op screen teardown |
| MemoryCardProblemDialog_Destroy | 0x80182134 | 32 | Delegates to DestroyImpl then free |
| MemoryCardProblemDialog_DestroyImpl | 0x80182154 | 84 | Actual dialog teardown |
| MemoryCardFileOpScreen_DestroyImpl | 0x801821A8 | 32 | File op impl teardown |
| FrontendState34_SetWidgetEnabled | 0x801821C8 | 120 | Toggles widget at +0x4E2C, mirrors to +0x6B10 |
| FrontendState34_Destroy | 0x80182240 | 80 | Frontend state cleanup |

### Group F: UiObject family (11 functions, 604 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| UiObject8037F4F8_Destroy | 0x80182290 | 116 | Vtable 0x8037F4F8, non-trivial teardown |
| UiObject8036EAB8_Destroy | 0x80182304 | 52 | Simple vtable install + free |
| UiObject8036EA80_Destroy | 0x80182338 | 52 | Same pattern |
| UiObject8036EA28Leaf_Destroy | 0x8018236C | 52 | Same pattern |
| UiObject8036EA28_Destroy | 0x801823A0 | 108 | Installs leaf vtable + frees |
| UiObject8036E9B0_Destroy | 0x8018240C | 52 | Same pattern |
| UiObject8036E940_Destroy | 0x80182440 | 52 | Same pattern |
| UiObject8036E908_Destroy | 0x80182474 | 52 | Same pattern |
| UiObject8036E8D0_Destroy | 0x801824A8 | 52 | Same pattern |
| UiObject8036E898_Destroy | 0x801824DC | 52 | Same pattern |
| UiObject8036E860_Destroy | 0x80182510 | 52 | Same pattern |

### Group G: Vtable stubs and slot functions (68 functions, ~340 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| fn_80182544 | 0x80182544 | 4 | blr (vtable slot stub) |
| fn_80182548 | 0x80182548 | 28 | Slot function |
| fn_80182564 | 0x80182564 | 16 | Slot function |
| fn_80182574 | 0x80182574 | 60 | Slot function |
| fn_801825B0 | 0x801825B0 | 4 | blr |
| fn_801825B4 | 0x801825B4 | 4 | blr |
| fn_801825B8 | 0x801825B8 | 4 | blr |
| fn_801825BC | 0x801825BC | 12 | Slot function |
| fn_801825C8 | 0x801825C8 | 4 | blr |
| fn_801825CC | 0x801825CC | 4 | blr |
| fn_801825D0 | 0x801825D0 | 36 | Slot function |
| fn_801825F4 | 0x801825F4 | 36 | Slot function |
| fn_80182618 | 0x80182618 | 4 | blr |
| fn_8018261C | 0x8018261C | 4 | blr |
| fn_80182620 | 0x80182620 | 8 | Return sda21 lbl_80405BEC |
| fn_80182628 | 0x80182628 | 8 | Return 0 |
| fn_80182630 | 0x80182630 | 4 | blr |
| fn_80182634 | 0x80182634 | 36 | Wrapper: call fn_8018267C then return float at +0x68 |
| fn_80182658 | 0x80182658 | 36 | Wrapper: call fn_8018267C then return float at +0x6C |
| fn_8018267C | 0x8018267C | 8 | Return *this (deref +0x0) |
| fn_80182684 | 0x80182684 | 16 | Return float at +0x18 + index*0xC |
| fn_80182694 | 0x80182694 | 52 | Calls fn_8023D904 + fn_8020B34C |
| fn_801826C8..fn_80182758 | 0x801826C8 | 144 | 5 thin wrappers to fn_801420C4/D4/1C8/278/2B4 |
| fn_8018277C | 0x8018277C | 16 | Set bit 31 of +0x134 |
| fn_8018278C | 0x8018278C | 16 | Clear bit 31 of +0x134 |
| fn_8018279C | 0x8018279C | 8 | Return 1 |
| fn_801827A4 | 0x801827A4 | 4 | blr |
| fn_801827A8 | 0x801827A8 | 8 | Return 1 |
| fn_801827B0 | 0x801827B0 | 8 | Return 1 |
| fn_801827B8 | 0x801827B8 | 4 | blr |
| fn_801827BC | 0x801827BC | 4 | blr |
| fn_801827C0 | 0x801827C0 | 4 | blr |
| fn_801827C4..fn_8018292C | 0x801827C4 | 360 | 10 thin wrappers to fn_80138C9C/EC8/B84/1A4/51C/698/5CC/098/7A0/7F0/864 |
| fn_80182950 | 0x80182950 | 8 | Return 1 |
| fn_80182958 | 0x80182958 | 8 | Return 1 |
| fn_80182960 | 0x80182960 | 4 | blr |
| fn_80182964 | 0x80182964 | 12 | this->+0x1A8 = 1 |
| fn_80182970 | 0x80182970 | 12 | this->+0x1A8 = 0 |
| fn_8018297C | 0x8018297C | 4 | blr |
| fn_80182980 | 0x80182980 | 4 | blr |

### Group H: Constructor + late stubs + destructor (15 functions, ~490 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| fn_80182984 | 0x80182984 | 84 | Constructor: installs 4 vtable slots (+0x30, +0x190, +0x1AC, +0x4AC), calls fn_801E44C8 |
| fn_801829D8 | 0x801829D8 | 8 | Return 5 |
| fn_801829E0..fn_801829F8 | 0x801829E0 | 28 | blr stubs |
| fn_801829FC | 0x801829FC | 8 | Return this->+0x08 |
| fn_80182A04 | 0x80182A04 | 8 | Return &this->+0x0C |
| fn_80182A0C | 0x80182A0C | 4 | blr |
| fn_80182A10 | 0x80182A10 | 52 | Init: calls fn_80167060 + fn_800DB0E0(&this->+0x8) |
| fn_80182A44 | 0x80182A44 | 56 | Teardown: calls fn_800DB1B8(&this->+0x8) + fn_80166E80 |
| fn_80182A7C..fn_80182AD4 | 0x80182A7C | 88 | blr stubs + 2 wrappers to fn_801258B4/C4 |
| fn_80182AD8 | 0x80182AD8 | 308 | Complex destructor with dynamic array cleanup at +0x3D8 |
| fn_80182C0C | 0x80182C0C | 12 | Return lbl_8034B94C |
| fn_80182C18 | 0x80182C18 | 8 | Return 1 |
| fn_80182C20 | 0x80182C20 | 36 | Wrapper: fn_80177274 |

### Group I: Accessor/vtable dispatch stubs (38 functions, ~480 bytes)

| Function | Address | Size | Notes |
|----------|---------|------|-------|
| fn_80182C44 | 0x80182C44 | 4 | blr |
| fn_80182C48 | 0x80182C48 | 8 | Return this->+0xD10 |
| fn_80182C50 | 0x80182C50 | 8 | Return &this->+0x34C |
| fn_80182C58 | 0x80182C58 | 8 | Return &this->+0x34 |
| fn_80182C60 | 0x80182C60 | 56 | Vtable dispatch on +0x190 (lha/lwz/blrl pattern at +0x78) |
| fn_80182C98 | 0x80182C98 | 8 | Return &this->+0x64 |
| fn_80182CA0 | 0x80182CA0 | 4 | blr |
| fn_80182CA4 | 0x80182CA4 | 8 | Return &this->+0x138 |
| fn_80182CAC | 0x80182CAC | 52 | Vtable dispatch on +0x30 (lha/lwz/blrl at +0x128) |
| fn_80182CE0 | 0x80182CE0 | 32 | Conditional set: this->+0x16C = val; if(val) +0x24=1 else +0x24=0 |
| fn_80182D00..fn_80182ED4 | 0x80182D00 | 468 | 13 thin wrappers dispatching r5 to various fn_80115xxx functions |

## Technical analysis

### Calling conventions
- All destructors take `(this, flags)`. If `flags & 1`, free with `fn_801BB9E0`.
- `fn_802D2124` is the standard sub-object destructor helper: `(subobj_ptr, flags)`.
- `fn_802D6D6C` is a variant destructor helper.
- `fn_8004C938`, `fn_8004A2DC` are cleanup helpers for sub-object arrays.
- `fn_8003D790` is a string/asset cleanup helper.

### Key data structures
- **UnlockablesMenuItem**: Large object (0x9F8+ bytes). Contains 5 sub-objects at offsets +0x19C, +0x388, +0x524, +0x6C0, +0x85C, each freed via fn_802D2124/fn_802D6D6C.
- **UnlockablesMenuState**: ~0x4258+ bytes. Contains a dynamic array of 0x540-byte elements (menu items). Destructor iterates backwards from +0x4254 to +0x354 calling vtable destroy on each.
- **UnlockablesMenuScreen**: ~0x34CF0+ bytes. Same iteration pattern for items at +0x44E4..+0x4CF0, plus sub-objects at +0x2E440 and +0x4258.
- **AudioSettingsScreen**: Similar to UnlockablesMenuScreen, with elements starting at +0x204AC.
- **MemoryCardProblemDialog/Screen**: Smaller objects. Vtable pointers: gMemoryCardProblemDialogVtable (0x80370C60), gMemoryCardFileOpScreenVtable (0x80371128).
- **FrontendState34**: Has widget at +0x4E2C and mirror state at +0x6B10. Vtable at gFrontendState34Vtable (0x8036EB30).
- **UiObject family**: 10 tiny vtable-wrapped objects. Common pattern: install vtable, call fn_801BB9E0 to free. The non-trivial one is UiObject8037F4F8_Destroy (116 bytes) which does sub-object cleanup.
- **fn_80182984 object**: Sets up 4 vtable slots at +0x30, +0x190, +0x1AC, +0x4AC. Labels: lbl_8036B758, lbl_8036B800, lbl_8036B688, lbl_8036B820.
- **fn_80182AD8 object**: Dynamic array at +0x3D8, sub-object at +0x50, cleanup via fn_80086274.

### Control flow patterns
- **0x540-byte element iteration**: UnlockablesMenuState, UnlockablesMenuScreen, and AudioSettingsScreen all iterate 0x540-byte elements in reverse. Each element has a vtable at +0x198 that is called with r4=0 to destroy. After all elements are destroyed, the backing array is freed via fn_8004C938/fn_8004A2DC.
- **Vtable install + conditional free**: All UiObject destructors follow: `this->vtable = gUiObjectVtable; if (flags & 1) fn_801BB9E0(this)`.
- **Vtable dispatch via lha/lwz/blrl**: fn_80182C60 and fn_80182CAC use the pattern: load vtable ptr from this->+Nx, load offset with lha, load function ptr with lwz, add offset to this, blrl. This is the GameCube/PowerPC virtual function call convention.

### Ghidra pseudocode — fn_80182984 (constructor, representative)
```c
void fn_80182984(UIObject *this) {
    this->vtable_30  = lbl_8036B820;
    this->vtable_190 = lbl_8036B758;
    this->vtable_1AC = lbl_8036B800;
    this->vtable_4AC = lbl_8036B688;
    fn_801E44C8(this);  // base class init
}
```

### Ghidra pseudocode — fn_80182AD8 (complex destructor, representative)
```c
void fn_80182AD8(UIObject *this, int flags) {
    DynamicArray *arr = (DynamicArray *)((char *)this + 0x3D8);
    if (arr->count > 0) {
        int len = arr->items[0]->length;
        for (int i = 0; i < len; i++) {
            void *item = arr->items[0]->data[i];
            if (item) {
                // vtable dispatch at +0x30 with r4=3
                void *vt = *(void **)((char *)item + 0x30);
                int offset = *(short *)((char *)vt + 0x38);
                void *fn = *(void **)((char *)vt + 0x3C);
                ((void(*)(void*, int))fn)((char *)item + offset, 3);
            }
        }
    }
    // Free backing array
    if (arr->items[0]) {
        fn_801BB9E0(arr->items[0]->data);
        fn_801BB9E0(arr->items[0]);
    }
    fn_80086274(&this->field_50, 2);  // cleanup sub-object
    if (flags & 1) fn_801BB9E0(this);
}
```

### Ghidra pseudocode — UnlockablesMenuState_Destroy (representative)
```c
void UnlockablesMenuState_Destroy(UnlockablesMenuState *this, int flags) {
    fn_8004C938(&this->field_2E440, 2);
    fn_8004A2DC(&this->field_4258, 2);
    // Iterate 0x540-byte elements backwards
    char *elem = (char *)this + 0x4254;
    char *base = (char *)this + 0x354;
    while (elem != base) {
        elem -= 0x540;
        void *vt = *(void **)(elem + 0x198);
        int offset = *(short *)((char *)vt + 0x08);
        void *fn = *(void **)((char *)vt + 0x0C);
        ((void(*)(void*, int))fn)(elem + offset, 0);
    }
    fn_802D2124(&this->field_1B8, 2);
    fn_8003D790(&this->field_10, 2);
    fn_802D96D0(this, flags);
}
```

## Dependencies
- **Prerequisites:**
  - `fn_801BB9E0` (placement free)
  - `fn_802D2124`, `fn_802D6D6C` (sub-object destructors)
  - `fn_8004C938`, `fn_8004A2DC` (array cleanup)
  - `fn_8003D790` (asset cleanup)
  - `fn_802D96D0` (base class destructor)
  - `fn_80086274` (field cleanup)
  - `fn_801E44C8` (base init)
  - `fn_80167060`, `fn_800DB0E0`, `fn_800DB1B8`, `fn_80166E80` (init/cleanup pair)
  - All vtable labels from rodata: `lbl_8036B758`, `lbl_8036B800`, `lbl_8036B688`, `lbl_8036B820`
  - Vtable labels: `gFrontendState34Vtable` (0x8036EB30), all UiObject vtables (0x8037F4F8, 0x8036EAB8, etc.)
  - `gMemoryCardProblemDialogVtable` (0x80370C60), `gMemoryCardFileOpScreenVtable` (0x80371128)
- **Dependents:**
  - Constructor code for UnlockablesMenuState, UnlockablesMenuScreen, AudioSettingsScreen, MemoryCardProblemDialog, MemoryCardFileOpScreen (not yet identified)
  - Update/input-handling code for these screens (not yet in this cluster)
  - The 13 thin wrappers at 0x80182D00..0x80182ED4 dispatch to fn_80115xxx which are likely in cluster P6 (0x801C5C2C)

## Acceptance criteria
- [ ] All 130 functions decompiled and matching
- [ ] Vtable slot assignments identified for the 4+ vtable families
- [ ] Struct layouts documented for UnlockablesMenuState, UnlockablesMenuScreen, AudioSettingsScreen, MemoryCardProblemDialog, MemoryCardFileOpScreen, FrontendState34, and fn_80182984 object
- [ ] Compiles with ninja
- [ ] Matching verified with objdiff (especially the 0x540-byte iteration loops which have specific register allocation)
- [ ] No regressions in existing decomp

## Risks
- **Very large struct layouts:** UnlockablesMenuScreen is >0x34CF0 bytes. Only a handful of field offsets are known from the destructors. The actual field purposes (widget pointers, animation state, etc.) are unknown.
- **Shared 0x540-byte element type:** The same element size and iteration pattern appears in UnlockablesMenuState, UnlockablesMenuScreen, and AudioSettingsScreen. Need to determine if these are the same type or different types with the same size.
- **Identical destructor patterns:** Many UiObject destructors are near-identical (52 bytes each: vtable install + conditional free). They differ only by vtable address. Confirming which vtable corresponds to which object requires constructor analysis.
- **fn_80182694 cross-reference:** This function calls `fn_8023D904` and `fn_8020B34C` which are in higher-priority clusters. May need those clusters decompiled first.
- **fn_80182AD8 dynamic array:** The array cleanup uses non-standard indexing (negative-index wrapping loop). The backing store structure is not fully understood.
