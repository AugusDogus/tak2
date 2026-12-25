# RAD Bink, GameCube part. ProDG 3.9.3 without the game's -ffast-math.
cflags_bink_ngc = ["-O2", "-G0", "-I include/sdk", "-I include/sdk/libc"]
LIBS = [
    {
        "lib": "bink_ngc",
        "mw_version": "ProDG/3.9.3",
        "cflags": cflags_bink_ngc,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "bink/src/sdk/decode/ngc/ngcsnd.c"),
            Object(Matching, "bink/src/sdk/decode/ngc/ngcfile.c"),
            Object(Matching, "bink/src/sdk/decode/ngc/ngcrgb.c"),
            Object(Matching, "bink/src/sdk/decode/ngc/ngcyuy2.c"),
            Object(Matching, "bink/src/sdk/decode/ngc/binkngc.c"),
        ],
    },
]
