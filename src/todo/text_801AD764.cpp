// Controller / input auxiliary vtable leaf cluster (issue #75).
//
// Address range: 0x801AEA50..0x801AEE5C (DOL .text); asm reference:
//   build/G2FE78/asm/auto_01_80182EF8_text.s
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

extern "C" {

#pragma dont_inline on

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

#pragma dont_inline off

}  // extern "C"
