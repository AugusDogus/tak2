// Controller profile persistence core (issue #73): DOL `0x801AD764..0x801AE010` (exclusive).
// Asm: `build/G2FE78/asm/auto_01_80182EF8_text.s`
//
// The `0x801AE9FC..0x801AEEB4` auxiliary batch (issues #74/#75) remains in `auto_01` until a
// single contiguous split `0x801AD764..0x801AEEB4` is possible without a dtk link-order cycle.

extern "C" {

#pragma dont_inline on

// ---------------------------------------------------------------------------
// Controller profile persistence blob (issue #73) — field layout from DOL asm.
//
// Primary 0x2000 page at `this + 0x68`:
//   +0x08  xorChecksum — XOR of `payloadWordCount` words starting at +0x20
//   +0x0C  magic       — 0xABBEABBE
//   +0x10  payloadWordCount — (factoryPayloadBytes + 3) >> 2
//   +0x20  payload; optional 0x20-byte override at payload+0x20 from `this+0xF4`
//          when `*(int*)(this+0x114) != 0`.
//
// Companion page at `(this+0x68) + 0x2000` (fn_801ADA44):
//   +0x08  0xFFFFFFFF, +0x0C 0x00BADBAD
//
// fn_801AD764 control template at `(clientBody - 0x20)`:
//   +0x00/+0x04  timebase (`fn_8019D7F8`), +0x08 0xABADFADE, +0x0C `*(void**)(this+8)`
// ---------------------------------------------------------------------------

enum : unsigned {
    kControllerProfileBlobMagic = 0xABBEABBEU,
    kControllerProfileAuxPageMagic = 0x00BADBADU,
    kControllerProfileControlTemplateMagic = 0xABADFADEU,
    kControllerProfilePageSize = 0x2000U,
};

typedef struct DtkTbPair {
    unsigned lo;
    unsigned hi;
} DtkTbPair;

extern int fn_8031A75C(int slot, void* storageCtx, void* outHandle);
extern int fn_8031AC24(int slot, void* storageCtx, unsigned allocBytes, void* outHandle);
extern int fn_8031B414(void* handleRef, void* buffer, int length, int arg4);
extern void fn_8031A878(void* handleRef);
extern void fn_80319A4C(int slot);
extern int fn_8031B850(int slot, void* auxHandle, void* outBlock);
extern int fn_8031BAD8(int slot, void* auxHandle, void* block);
extern DtkTbPair fn_8019D7F8(void);
extern void lbl_801909FC(void* dest, const void* src, int n);
extern void lbl_80190B8C(void* s, int c, int n);
extern unsigned lbl_80190E70(const char* s);
extern int fn_801BF5C4(void* factory, int a, int b);
extern int fn_801BF94C(void* obj);
extern void* fn_801BA0CC(int allocSize, int align);
extern void fn_801BFBC8(void* factoryObj, void* scratch, int payloadBytes);
extern void fn_801BF868(void* obj);
extern void fn_801BF510(void* obj, int mode);
extern void fn_801BAC74(void* p);
extern int fn_801AE11C(void* self, int err);

int fn_801ADA44(void* self, int slot, int reqSize);

int fn_801AD764(void* self, int slot, char* clientBody, int sizeHint) {
    auto* const th = (unsigned char*)self;
    int const openSt = fn_8031A75C(slot, *(void**)(th + 0x64), th + 0x74);
    if (openSt == -4) {
        int const built = fn_801ADA44(self, slot, sizeHint);
        if (built != 0) {
            *(int*)(th + 0x6c + (slot << 2)) = built;
            return built;
        }
    } else if (openSt != 0) {
        int const mapped = fn_801AE11C(self, openSt);
        *(int*)(th + 0x6c + (slot << 2)) = mapped;
        return mapped;
    }
    unsigned char* const meta = *(unsigned char**)(th + 0xc);
    int const adj = (int)(short)*(unsigned short*)(meta + 0x30);
    typedef int (*VtCb)(void*, int);
    VtCb const vfn = (VtCb) * (void**)(meta + 0x34);
    int const aligned = (sizeHint + 7) & ~7;
    int remain = vfn(th + adj, aligned + 0x40);
    unsigned char* const ctl = (unsigned char*)clientBody - 0x20;
    *(void**)(ctl + 0xc) = *(void**)(th + 8);
    *(unsigned*)(ctl + 8) = kControllerProfileControlTemplateMagic;
    DtkTbPair const tb = fn_8019D7F8();
    *(unsigned*)(ctl + 0) = tb.lo;
    *(unsigned*)(ctl + 4) = tb.hi;
    unsigned char* copySrc = ctl;
    void* const page0 = *(void**)(th + 0x68);
    void* const handleRef = th + 0x74;
    int* const statusSlot = (int*)(th + 0x6c + (slot << 2));
    int writeErr = 0;
    unsigned accumArg6 = kControllerProfilePageSize;
    for (;;) {
        if (remain == 0) {
            break;
        }
        int const chunk = remain >= 8 ? 8 : remain;
        int const chunkBytes = chunk << 13;
        lbl_801909FC(page0, copySrc, chunkBytes);
        if (chunk == remain) {
            unsigned char* dst = (unsigned char*)page0 + chunkBytes - 0x20;
            unsigned char* src = copySrc;
            int ctr = 0x18;
            while (ctr > 0) {
                *(unsigned*)(dst + 0) = *(unsigned*)(src + 0);
                *(unsigned*)(dst + 4) = *(unsigned*)(src + 4);
                *(unsigned*)(dst + 8) = *(unsigned*)(src + 8);
                *(unsigned*)(dst + 0xc) = *(unsigned*)(src + 0xc);
                *(unsigned*)(dst + 0x10) = *(unsigned*)(src + 0x10);
                *(unsigned*)(dst + 0x14) = *(unsigned*)(src + 0x14);
                ctr -= 0x18;
                src += 0x18;
                dst += 0x18;
            }
            *(unsigned*)(dst + 0) = *(unsigned*)(src + 0);
            *(unsigned*)(dst + 4) = *(unsigned*)(src + 4);
        }
        writeErr = fn_8031B414(handleRef, page0, chunkBytes, (int)accumArg6);
        if (writeErr != 0) {
            break;
        }
        accumArg6 += (unsigned)chunkBytes;
        copySrc += chunkBytes;
        remain -= chunk;
    }
    fn_8031A878(handleRef);
    fn_80319A4C(slot);
    if (writeErr == 0) {
        *statusSlot = 0xd;
        return 0;
    }
    int const mapped = fn_801AE11C(self, writeErr);
    *statusSlot = mapped;
    return mapped;
}

int fn_801ADA44(void* self, int slot, int reqSize) {
    auto* const th = (unsigned char*)self;
    unsigned char* const meta = *(unsigned char**)(th + 0xc);
    typedef int (*VtSz)(void*, int);
    int const adj = (int)(short)*(unsigned short*)(meta + 0x30);
    VtSz const vsz = (VtSz) * (void**)(meta + 0x34);
    int const al = (reqSize + 7) & ~7;
    int const vtBytes = vsz(th + adj, al + 0x40);
    unsigned const allocB = (unsigned)(vtBytes + 1) << 13;
    int const cr = fn_8031AC24(slot, *(void**)(th + 0x64), allocB, th + 0x74);
    if (cr == 0) {
        fn_80319A4C(slot);
        int const m = fn_801AE11C(self, cr);
        *(int*)(th + 0x6c + (slot << 2)) = m;
        return m;
    }
    unsigned char readStack[0xA0];
    for (int zi = 0; zi < 0xA0; ++zi) {
        readStack[zi] = 0;
    }
    int const br = fn_8031B850(slot, *(void**)(th + 0x78), readStack + 8);
    if (br != 0) {
        int const m = fn_801AE11C(self, br);
        *(int*)(th + 0x6c + (slot << 2)) = m;
        return m;
    }
    void* const factory = *(void**)(th + 0x60);
    void* tmpObj = (void*)fn_801BF5C4(factory, 0, 0);
    int const payBytes = fn_801BF94C(tmpObj);
    void* scratch = fn_801BA0CC(payBytes, 0x20);
    fn_801BFBC8(tmpObj, scratch, payBytes);
    fn_801BF868(tmpObj);
    if (tmpObj) {
        fn_801BF510(tmpObj, 3);
    }
    unsigned char* const page = *(unsigned char**)(th + 0x68);
    lbl_80190B8C(page, 0, (int)kControllerProfilePageSize);
    unsigned const wc = (unsigned)(payBytes + 3) >> 2;
    unsigned char* const payload = page + 0x20;
    *(unsigned*)(page + 0xc) = kControllerProfileBlobMagic;
    *(unsigned*)(page + 0x10) = wc;
    lbl_801909FC(payload, (unsigned char*)scratch + 0x20, payBytes - 0x20);
    if (*(int*)(th + 0x114)) {
        unsigned char* ov = payload + 0x20;
        unsigned char* src = th + 0xf4;
        int left = 0x18;
        while (left > 0) {
            *(unsigned*)(ov + 0) = *(unsigned*)(src + 0);
            *(unsigned*)(ov + 4) = *(unsigned*)(src + 4);
            *(unsigned*)(ov + 8) = *(unsigned*)(src + 8);
            *(unsigned*)(ov + 0xc) = *(unsigned*)(src + 0xc);
            *(unsigned*)(ov + 0x10) = *(unsigned*)(src + 0x10);
            *(unsigned*)(ov + 0x14) = *(unsigned*)(src + 0x14);
            left -= 0x18;
            ov += 0x18;
            src += 0x18;
        }
        *(unsigned*)(ov + 0) = *(unsigned*)(src + 0);
        *(unsigned*)(ov + 4) = *(unsigned*)(src + 4);
    }
    unsigned xorv = 0;
    unsigned const* pw = (unsigned const*)payload;
    for (unsigned i = 0; i < wc; ++i) {
        xorv ^= pw[i];
    }
    *(unsigned*)(page + 8) = xorv;
    unsigned char* const page2 = page + kControllerProfilePageSize;
    *(unsigned*)(page2 + 0xc) = kControllerProfileAuxPageMagic;
    *(unsigned*)(page2 + 8) = 0xffffffffu;
    int wbig = fn_8031B414(th + 0x74, page, 0x4000, 0);
    int auxErr = wbig;
    if (wbig == 0) {
        unsigned char* r27 = (unsigned char*)scratch;
        *(unsigned*)(readStack + 0x40) = 0x20u;
        *(unsigned*)(readStack + 0x38) = 0x60u;
        unsigned char* r11base = r27 + 3;
        unsigned char b36 = readStack[0x36];
        {
            unsigned t = (unsigned)b36;
            t = (t >> 2) & 0x3fu;
            unsigned r9 = r27[0] | t;
            b36 = (unsigned char)r9;
            r9 &= 0xfbu;
            unsigned r0b = r27[2];
            r0b = (unsigned char)(r0b | r9);
            b36 = (unsigned char)r0b;
        }
        readStack[0x36] = b36;
        int r5lim = 0;
        if (r11base[0] != 0) {
            for (int k = 1; k <= 7; ++k) {
                if (r11base[k] == 0) {
                    break;
                }
                r5lim++;
            }
        }
        unsigned short h3c = 0;
        unsigned short h3e = 0;
        unsigned char* row = r11base;
        for (int ctr = 0; ctr < 8; ++ctr) {
            int r8 = ctr;
            int r7 = ctr * 2;
            int r10 = r8 + r8;
            if (r8 < r5lim) {
                unsigned r0w = h3c;
                unsigned m1 = 3u << r7;
                unsigned m2 = 1u << r7;
                r0w = (r0w & ~m1) | m2;
                h3c = (unsigned short)r0w;
            } else {
                unsigned r0w = h3c;
                unsigned m1 = 3u << r7;
                r0w &= ~m1;
                h3c = (unsigned short)r0w;
            }
            unsigned bytev = row[r8];
            unsigned msk = 3u << r10;
            unsigned r9 = h3e;
            r9 &= ~msk;
            r9 |= (bytev & 0xffu) << r10;
            h3e = (unsigned short)r9;
        }
        *(unsigned short*)(readStack + 0x3c) = h3c;
        *(unsigned short*)(readStack + 0x3e) = h3e;
        auxErr = fn_8031BAD8(slot, *(void**)(th + 0x78), readStack + 8);
    }
    fn_801BAC74(scratch);
    int const mapped = fn_801AE11C(self, auxErr);
    *(int*)(th + 0x6c + (slot << 2)) = mapped;
    return mapped;
}

void fn_801ADD8C(void* self, void* argR4) {
    auto* const th = (unsigned char*)self;
    unsigned char* const meta = *(unsigned char**)(th + 0xc);
    typedef void (*Fn)(void*, void*, void*);
    int const d = (int)(short)*(unsigned short*)(meta + 0xb8);
    Fn const f = (Fn) * (void**)(meta + 0xbc);
    f(th + d, *(void**)(th + 0x5c), argR4);
}

int fn_801ADDC8(void* self, int slot, const char* src) {
    auto* const th = (unsigned char*)self;
    *(int*)(th + 0x114) = 1;
    unsigned char* const cache = th + 0xf4;
    unsigned const srclen = lbl_80190E70(src);
    for (int i = 0; i < 32; ++i) {
        if ((unsigned)i < srclen) {
            cache[i] = ((const unsigned char*)src)[i];
        } else {
            cache[i] = 0x20;
        }
    }
    int const st = fn_8031A75C(slot, *(void**)(th + 0x64), th + 0x74);
    if (st == -4) {
        *(int*)(th + 0x6c + (slot << 2)) = 0;
        return 0;
    }
    if (st != 0) {
        int const m = fn_801AE11C(self, st);
        *(int*)(th + 0x6c + (slot << 2)) = m;
        return m;
    }
    void* const factory = *(void**)(th + 0x60);
    void* tmpObj = (void*)fn_801BF5C4(factory, 0, 0);
    int const payBytes = fn_801BF94C(tmpObj);
    void* scratch = fn_801BA0CC(payBytes, 0x20);
    fn_801BFBC8(tmpObj, scratch, payBytes);
    fn_801BF868(tmpObj);
    if (tmpObj) {
        fn_801BF510(tmpObj, 3);
    }
    unsigned char* const page = *(unsigned char**)(th + 0x68);
    lbl_80190B8C(page, 0, (int)kControllerProfilePageSize);
    unsigned const wc = (unsigned)(payBytes + 3) >> 2;
    unsigned char* const payload = page + 0x20;
    *(unsigned*)(page + 0xc) = kControllerProfileBlobMagic;
    *(unsigned*)(page + 0x10) = wc;
    lbl_801909FC(payload, (unsigned char*)scratch + 0x20, payBytes - 0x20);
    unsigned char* ov = payload + 0x20;
    unsigned char* csrc = th + 0xf4;
    int left = 0x18;
    while (left > 0) {
        *(unsigned*)(ov + 0) = *(unsigned*)(csrc + 0);
        *(unsigned*)(ov + 4) = *(unsigned*)(csrc + 4);
        *(unsigned*)(ov + 8) = *(unsigned*)(csrc + 8);
        *(unsigned*)(ov + 0xc) = *(unsigned*)(csrc + 0xc);
        *(unsigned*)(ov + 0x10) = *(unsigned*)(csrc + 0x10);
        *(unsigned*)(ov + 0x14) = *(unsigned*)(csrc + 0x14);
        left -= 0x18;
        ov += 0x18;
        csrc += 0x18;
    }
    *(unsigned*)(ov + 0) = *(unsigned*)(csrc + 0);
    *(unsigned*)(ov + 4) = *(unsigned*)(csrc + 4);
    unsigned xorv = 0;
    unsigned const* pw = (unsigned const*)payload;
    for (unsigned i = 0; i < wc; ++i) {
        xorv ^= pw[i];
    }
    *(unsigned*)(page + 8) = xorv;
    int werr = fn_8031B414(th + 0x74, page, (int)kControllerProfilePageSize, 0);
    if (werr != 0) {
        fn_8031A878(th + 0x74);
        fn_80319A4C(slot);
    }
    fn_801BAC74(scratch);
    int const mapped = fn_801AE11C(self, werr);
    *(int*)(th + 0x6c + (slot << 2)) = mapped;
    return mapped;
}

#pragma dont_inline off

}  // extern "C"