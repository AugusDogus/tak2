# newlib 1.8.2 libm, float functions, as built by SN Systems.
cflags_libm = [
    "-O2", "-mfast-cast", "-msafe-sda", "-G 1024", "-fno-builtin", "-mstrict-align",
]
LIBS = [
    {
        "lib": "libm",
        "mw_version": "ProDG/3.9.3",
        "cflags": cflags_libm,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "libm/ef_acos.c"),
            Object(Matching, "libm/ef_asin.c"),
            Object(Matching, "libm/ef_atan2.c"),
            Object(Matching, "libm/ef_exp.c"),
            Object(Matching, "libm/ef_fmod.c"),
            Object(Matching, "libm/ef_pow.c"),
            Object(Matching, "libm/ef_sqrt.c"),
            Object(Matching, "libm/sf_atan.c"),
            Object(Matching, "libm/sf_cos.c"),
            Object(Matching, "libm/sf_fabs.c"),
            Object(Matching, "libm/sf_floor.c"),
            Object(Matching, "libm/sf_sin.c"),
            Object(Matching, "libm/sf_tan.c"),
            Object(Matching, "libm/sf_scalbn.c"),
            Object(Matching, "libm/kf_cos.c"),
            Object(Matching, "libm/kf_sin.c"),
            Object(Matching, "libm/kf_tan.c"),
            Object(Matching, "libm/ef_rem_pio2.c"),
            Object(Matching, "libm/sf_copysign.c"),
            Object(Matching, "libm/kf_rem_pio2.c"),
            Object(Matching, "libm/ef_log.c"),
            Object(Matching, "libm/ef_log10.c"),
            Object(Matching, "libm/sf_ceil.c"),
        ],
    },
]
