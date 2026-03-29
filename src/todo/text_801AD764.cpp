// Controller profile / input cluster (issues #74, #75).
//
// Address range: 0x801AE9FC..0x801AEEB4 (DOL .text, exclusive end); asm:
//   build/G2FE78/asm/todo/text_801AD764.s
//
// --- lbl_803D3420 + fn_801AE9FC (issue #74) ---
// `lbl_803D3420` is a .bss object of size 0x820 (see `auto_05_803BE9A0_bss.s`). The default
// owner-table pointer pair `lbl_804055B0` lists `ptr = lbl_803D3420` with count 5 in .sdata,
// so this backing store is tied to the controller-profile default table, not a stack temp.
// `fn_801AE9FC` only runs when r4 == 0xFFFF (asm: `li 0` + `ori _,_,0xFFFF`); that bit pattern
// is 65535 as a 32-bit word and matches `(int16_t)-1` in the low half; treat as a wildcard /
// "unspecified secondary" slot argument until call sites prove otherwise. When the wildcard
// matches: slot 0 calls `fn_801ABF7C(&lbl_803D3420, 2)`; non-zero slot calls
// `fn_801ABEE0(&lbl_803D3420, r4)`
// with r4 preserved (still 0xFFFF from the caller). `fn_801AEE5C` / `fn_801AEE88` are runtime
// table entries (ctors_dtors.s) that call `fn_801AE9FC` with (1,0xFFFF) and (0,0xFFFF).
//
// --- Auxiliary vtable leaves (issue #75) ---
// Address range within TU: 0x801AEA50..0x801AEE5C; asm was split from auto_01 for the leaf batch.
//
// Pattern: reinstall a small rodata vtable at a fixed `this` offset, then optionally
// `fn_801BB9E0(this)` when (flags & 1). Several symbols are machine duplicates at
// different addresses (vtable pointer and store offset differ). Final C++ class names
// for these bases are still TBD; keep `void*`/`char*` until the controller-profile PRD
// names land.

extern char lbl_80379160;
extern char lbl_803791E8;
extern char lbl_80379218;
extern char lbl_80379288;
extern char lbl_803792E0;
// `fn_801AEE1C`: returns pointer to rodata string "Keyboard" (lbl_80378620); treat as a
// stable display/device label for the keyboard path; not proof of the surrounding C++ type name.
extern char lbl_80378620[];

extern void fn_801BB9E0(void* p);

// Forward: global profile table helpers (persistence / slot integration; names TBD).
extern void fn_801ABEE0(void* table, int param);
extern void fn_801ABF7C(void* table, int param);
extern char lbl_803D3420[];

extern "C" {

#pragma dont_inline on

// Wildcard secondary argument matching DOL `cmpw r4, 0xFFFF` (see issue #74 header).
enum { kControllerProfileGlobalSecondaryWildcard = 0xFFFF };

void fn_801AE9FC(int slot, int secondary) {
    if (secondary != kControllerProfileGlobalSecondaryWildcard) {
        return;
    }
    void* const table = lbl_803D3420;
    if (slot == 0) {
        fn_801ABF7C(table, 2);
    } else {
        fn_801ABEE0(table, secondary);
    }
}

void fn_801AEA50(void* self, int flags) {
    char* const th = (char*)self;
    *(void**)(th + 0xa8) = (void*)&lbl_80379288;
    if (flags & 1) {
        fn_801BB9E0(th);
    }
}

void fn_801AEA84(void* self, int flags) {
    char* const th = (char*)self;
    *(void**)(th + 0xe8) = (void*)&lbl_80379218;
    if (flags & 1) {
        fn_801BB9E0(th);
    }
}

int fn_801AEAB8(void) {
    return 0;
}

int fn_801AEAC0(void) {
    return 0;
}

int fn_801AEAC8(void) {
    return 0;
}

void fn_801AEAD0(void) {}

void fn_801AEAD4(void) {}

int fn_801AEAD8(void) {
    return 0;
}

void fn_801AEAE0(void* self, int flags) {
    char* const th = (char*)self;
    *(void**)(th + 0x384) = (void*)&lbl_803791E8;
    if (flags & 1) {
        fn_801BB9E0(th);
    }
}

int fn_801AEB14(void) {
    return 1;
}

void fn_801AEB1C(void) {}

void fn_801AEB20(void) {}

void fn_801AEB24(void* self, int flags) {
    char* const th = (char*)self;
    *(void**)th = (void*)&lbl_80379160;
    if (flags & 1) {
        fn_801BB9E0(th);
    }
}

void fn_801AEB58(void) {}

void fn_801AEB5C(void) {}

void fn_801AEB60(void) {}

void fn_801AEB64(void) {}

void fn_801AEB68(void) {}

int fn_801AEB6C(void) {
    return 1;
}

int fn_801AEB74(void) {
    return 1;
}

void* fn_801AEB7C(void* /*unused*/, void* b) {
    return b;
}

int fn_801AEC88(void) {
    return 0;
}

int fn_801AEC90(void) {
    return 0;
}

int fn_801AEC98(void* /*ctx*/, void* outA, void* outB) {
    *(int*)outA = 0;
    *(int*)outB = 0;
    return 0;
}

int fn_801AECAC(void* /*ctx*/, void* /*unused_r4*/, void* outA, void* outB) {
    *(int*)outA = 0;
    *(int*)outB = 0;
    return 0;
}

int fn_801AECC0(void* /*ctx*/, void* out) {
    *(int*)out = 0;
    return 0;
}

int fn_801AECD0(void* /*ctx*/, void* /*unused_r4*/, void* out) {
    *(int*)out = 0;
    return 0;
}

void fn_801AEDE8(void* self, int flags) {
    char* const th = (char*)self;
    *(void**)(th + 0xe8) = (void*)&lbl_80379218;
    if (flags & 1) {
        fn_801BB9E0(th);
    }
}

const char* fn_801AEE1C(void) {
    return lbl_80378620;
}

void fn_801AEE28(void* self, int flags) {
    char* const th = (char*)self;
    *(void**)(th + 4) = (void*)&lbl_803792E0;
    if (flags & 1) {
        fn_801BB9E0(th);
    }
}

void fn_801AEE5C(void) {
    fn_801AE9FC(1, kControllerProfileGlobalSecondaryWildcard);
}

void fn_801AEE88(void) {
    fn_801AE9FC(0, kControllerProfileGlobalSecondaryWildcard);
}

#pragma dont_inline off

}  // extern "C"
