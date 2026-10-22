#ifndef GAME_FCMP_H
#define GAME_FCMP_H
// Ordered float compares: false when either operand is a NaN, like the original's fcmpu + blt/bgt/ble-by-cror tests.
// -ffast-math lets g++ turn `a < b` into `!(a >= b)` and so on, which changes the NaN result; these work on the bit
// patterns of the locals (portable_source.md rule 8) so the result is the same on the PowerPC and on the host.
static inline unsigned FcKey(float f) {
    unsigned b = *(unsigned*)&f;
    if ((b << 1) == 0) b = 0;                     // -0.0 == +0.0
    return (b & 0x80000000u) ? ~b : (b | 0x80000000u);   // monotonic key
}
static inline bool FcNan(float f) {
    unsigned b = *(unsigned*)&f;
    return (b & 0x7fffffffu) > 0x7f800000u;
}
static inline bool OLt(float a, float b) { return !FcNan(a) && !FcNan(b) && FcKey(a) < FcKey(b); }
static inline bool OGt(float a, float b) { return OLt(b, a); }
static inline bool OLe(float a, float b) { return !FcNan(a) && !FcNan(b) && FcKey(a) <= FcKey(b); }
static inline bool OGe(float a, float b) { return OLe(b, a); }
#endif
