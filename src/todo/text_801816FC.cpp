// RE target scaffold for the top-priority unnamed text cluster.
//
// Address range: 0x801816FC..0x80182EF8
//
// Early observations from build/G2FE78/asm/todo/text_801816FC.s:
// - fn_801816FC and fn_80181AE4 look like closely related destructors or teardown
//   helpers. Both install gAvatarCollisionShapeVtable and optionally free `this`.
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
// - The later 0x801821C8 helper is a behavior toggle, not a destructor: it flips the
//   subobject at `this + 0x4E2C` and mirrors the enabled state into `this + 0x6B10`.
// - The separate 0x8036EB30 family is still intentionally named conservatively as
//   gFrontendState34Vtable: constructor 0x800586EC only proves that it is allocated
//   when global frontend state 0x34 is active, with child widgets at +0x14F0/+0x168C.
//   Its first local behavior/helper is now FrontendState34_SetWidgetEnabled and its
//   local destructor is FrontendState34_Destroy.
// - 0x80182290 tears down a tiny shared object family with vtable 0x8037F4F8 that also
//   appears in the generic engine code around 0x802165EC; its semantic type is still open.
// - The following tiny wrapper dtors remain intentionally address-tagged rather than
//   overfit: UiObject8037F4F8_Destroy, UiObject8036EAB8_Destroy,
//   UiObject8036EA80_Destroy, UiObject8036EA28Leaf_Destroy,
//   UiObject8036EA28_Destroy, UiObject8036E9B0_Destroy, UiObject8036E940_Destroy,
//   UiObject8036E908_Destroy, UiObject8036E8D0_Destroy, UiObject8036E898_Destroy,
//   and UiObject8036E860_Destroy.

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

// fn_80182CE0: store val at +0x16C, mirror boolean into +0x24
void fn_80182CE0(void* self, int val) {
    *(int*)((char*)self + 0x16C) = val;
    *(int*)((char*)self + 0x24) = val ? 1 : 0;
}

// --- Frontend UI constructor / vtable init ---

extern void* lbl_8036B758;
extern void* lbl_8036B800;
extern void* lbl_8036B688;
extern void* lbl_8036B820;
extern void fn_801E44C8(void* self);

// fn_80182984: Constructor — installs 4 vtable slots, calls base-class init.
// vtable slots: +0x190 = lbl_8036B758, +0x1AC = lbl_8036B800,
//               +0x4AC = lbl_8036B688, +0x30 = lbl_8036B820
void fn_80182984(void* self) {
    void** obj = (void**)self;
    obj[0x190 / 4] = &lbl_8036B758;
    obj[0x1AC / 4] = &lbl_8036B800;
    obj[0x4AC / 4] = &lbl_8036B688;
    obj[0x30 / 4] = &lbl_8036B820;
    fn_801E44C8(self);
}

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
