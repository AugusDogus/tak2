# RAD Bink, the frame reader, audio decoder and memory helpers. SN ProDG 3.9.3, no small data, IEEE float compares.
cflags_bink = [
    "-O2", "-G0", "-I src/bink/src/sdk/decode", "-I src/bink/src/sdk", "-I src/bink/shared", "-I src/bink/shared/time",
    "-I include/sdk", "-I include/sdk/libc", f"-I build/{config.version}/include",
]
LIBS = [
    {
        "lib": "bink_core",
        "mw_version": "ProDG/3.9.3",
        "cflags": cflags_bink,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "bink/src/sdk/decode/binkread.c"),
            Object(Matching, "bink/shared/radmem.c"),
            Object(Matching, "bink/src/sdk/decode/binkacd.c"),
            Object(Matching, "bink/shared/time/radcb.c"),
            Object(Matching, "bink/src/sdk/popmal.c"),
        ],
    },
]
